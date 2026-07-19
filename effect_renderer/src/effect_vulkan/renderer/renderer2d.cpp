#include "effect_common/debug/error.hpp"
#include "effect_common/debug/logger.hpp"
#include "effect_common/util/util.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/renderer/vulkan_renderer2d.hpp"
#include "effect_vulkan/constants.hpp"
#include "effect_vulkan/pipeline/push_constants.hpp"
#include "effect_vulkan/synchronisation/barriers.hpp"
#include "effect_vulkan/texture/sprite.hpp"
#include "vulkan/vulkan.hpp"
#include <expected>
#include <filesystem>
#include <format>
#include <glm/gtc/matrix_transform.hpp>
#include <span>
#include <string>
#include <string_view>
#include <vk_video/vulkan_video_codec_h264std.h>
#include <vulkan/vulkan_core.h>

using namespace effect::renderer::vulkan;

void Renderer2D::begin_frame() {
    m_frame_indices.frame_number += 1;
    m_frame_indices.frame_in_flight =
        m_frame_indices.frame_number % FRAMES_IN_FLIGHT;
    auto& current_frame = m_frames[m_frame_indices.frame_in_flight];
    current_frame.wait_and_reset(m_device);
    m_transfer_queue->begin_frame(m_frame_indices.frame_in_flight);

    if (m_resize_needed) {
        m_resize();
        m_resize_needed = false;
    }

    m_swapchain.next_image(m_device, current_frame.frame(),
                           m_frame_indices.frame_in_flight);

    auto cmd = current_frame.command_buffer();
    auto& draw_image = m_render_data.images.at("DrawImage");
    auto& depth_image = m_render_data.images.at("DepthImage");
    auto& draw_pipeline = m_render_data.pipelines.at("DrawPipeline");
    auto& index_buffer = m_render_data.buffers.at("IndexBuffer");

    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
    cmd.begin(begin_info);

    insert_image_barrier(cmd, BarrierType::eSwapchainUndefinedToDraw,
                         current_frame.frame().swapchain_image);
    insert_image_barrier(cmd, BarrierType::eDrawImageUndefinedToDraw,
                         draw_image.image());
    insert_image_barrier(cmd, BarrierType::eDepthImageUndefinedToDraw,
                         depth_image.image(), depth_image.subresource_range());

    auto clear_value = vk::ClearValue{}.setColor({0.51f, 0.78, 1.0, 1.0});
    auto colour_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(draw_image.image_view())
            .setImageLayout(vk::ImageLayout::eAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eClear)
            .setStoreOp(vk::AttachmentStoreOp::eStore)
            .setClearValue(clear_value);

    auto rendering_info =
        vk::RenderingInfo{}
            .setRenderArea({vk::Offset2D{0, 0}, m_window_size})
            .setLayerCount(1)
            .setColorAttachments(colour_attachment_info);

    cmd.beginRendering(rendering_info);
    cmd.bindPipeline(vk::PipelineBindPoint::eGraphics,
                     draw_pipeline.pipeline());
    cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                           draw_pipeline.layout(), 0,
                           m_sprite_registry.sprite_set().set, {});

    current_frame.write_uniform(
        m_device, *m_transfer_queue,
        {.view_matrix = m_camera.view,
         .screen_dims = {m_swapchain.extent().width,
                         m_swapchain.extent().height},
         .resolution_scale = m_pixel_scaling.resolution_scaling,
         .sprite_scale = m_pixel_scaling.sprite_scaling});
    cmd.setViewport(
        0, vk::Viewport{}
               .setX(0)
               .setY(m_swapchain.extent().height)
               .setMinDepth(0.0)
               .setMaxDepth(1.0)
               .setWidth(m_swapchain.extent().width)
               .setHeight(-static_cast<int32_t>(m_swapchain.extent().height)));
    cmd.setScissor(0, vk::Rect2D{vk::Offset2D{0, 0}, m_swapchain.extent()});
    cmd.bindIndexBuffer(index_buffer.buffer(), 0, vk::IndexType::eUint32);
}

void Renderer2D::draw_sprite_batch(std::span<PixelActor2D> transforms,
                                   SpriteID sprite) {
    if (transforms.empty()) {
        return;
    }
    if (!m_sprite_registry.contains(sprite)) {
        effect::log_err(
            std::format(
                "Tried to draw sprite: idx: {}, gen: {}, that does not exist",
                sprite.index, sprite.generation),
            std::source_location::current(), true);
    }
    auto& draw_pipeline = m_render_data.pipelines.at("DrawPipeline");
    auto& sprite_data = m_sprite_registry.sprite(sprite);
    const auto& dims = sprite_data.image().extent();
    auto& current_frame = m_frames[m_frame_indices.frame_in_flight];
    auto cmd = current_frame.command_buffer();
    auto instance_offset = current_frame.write_instance_data(
        m_device, *m_transfer_queue, transforms);
    auto vertex_push_constants = PushConstants::Pixel2D::Vertex{
        .entity_data = current_frame.instance_buffer().address(m_device),
        .scene_data = current_frame.uniform_buffer().address(m_device),
        .sprite_dims = {static_cast<float>(dims.height),
                        static_cast<float>(dims.width)}};
    cmd.pushConstants(draw_pipeline.layout(), vk::ShaderStageFlagBits::eVertex,
                      0, sizeof(vertex_push_constants), &vertex_push_constants);

    auto fragment_push_constants =
        PushConstants::Pixel2D::Fragment{.texture_idx = sprite.index};
    cmd.pushConstants(
        draw_pipeline.layout(), vk::ShaderStageFlagBits::eFragment,
        sizeof(vertex_push_constants), sizeof(fragment_push_constants),
        &fragment_push_constants);

    cmd.drawIndexed(3, transforms.size(), 0, 0, instance_offset);
}

void Renderer2D::end_frame() {
    auto& current_frame = m_frames[m_frame_indices.frame_in_flight];
    auto cmd = current_frame.command_buffer();

    cmd.endRendering();

    auto& draw_image = m_render_data.images.at("DrawImage");
    auto& post_process_pipeline =
        m_render_data.pipelines.at("PostProcessPipeline");
    auto& post_process_set = m_render_data.descriptor_sets.at("PostProcessSet");

    insert_image_barrier(cmd, BarrierType::eDrawImageDrawToLocalRead,
                         draw_image.image(), draw_image.subresource_range(),
                         vk::DependencyFlagBits::eByRegion);

    auto colour_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(current_frame.frame().swapchain_image_view)
            .setImageLayout(vk::ImageLayout::eAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eDontCare)
            .setStoreOp(vk::AttachmentStoreOp::eStore);

    auto rendering_info =
        vk::RenderingInfo{}
            .setRenderArea({vk::Offset2D{0, 0}, m_window_size})
            .setLayerCount(1)
            .setColorAttachments(colour_attachment_info);

    cmd.beginRendering(rendering_info);
    cmd.bindPipeline(vk::PipelineBindPoint::eGraphics,
                     post_process_pipeline.pipeline());
    cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                           post_process_pipeline.layout(), 0,
                           post_process_set.set, {});

    cmd.setViewport(
        0, vk::Viewport{}
               .setX(0)
               .setY(m_swapchain.extent().height)
               .setMinDepth(0.0)
               .setMaxDepth(1.0)
               .setWidth(m_swapchain.extent().width)
               .setHeight(-static_cast<int32_t>(m_swapchain.extent().height)));
    cmd.setScissor(0, vk::Rect2D{vk::Offset2D{0, 0}, m_swapchain.extent()});

    cmd.draw(3, 1, 0, 0);

    cmd.endRendering();
    insert_image_barrier(cmd, BarrierType::eSwapchainDrawToPresent,
                         current_frame.frame().swapchain_image);
    cmd.end();
    // TODO: Transfer queue wait idle should really happen here..
    m_queue.submit(m_device, current_frame.frame(), m_transfer_queue.get());
    m_swapchain.present(m_queue, m_device);
}

std::expected<effect::renderer::SpriteID, effect::common::SpriteError>
Renderer2D::load_sprite(std::filesystem::path path, std::string_view name) {
    return m_sprite_registry.load_sprite(m_device, *m_transfer_queue, path,
                                         std::string(name));
}

effect::renderer::Dimensions2D Renderer2D::sprite_size_pixels(SpriteID id) {
    return m_sprite_registry.sprite_size_pixels(id);
}

effect::renderer::Size2D Renderer2D::sprite_size(SpriteID id) {
    auto& draw_image = m_render_data.images.at("DrawImage");
    return m_sprite_registry.sprite_size(
        id, {.width = SCREEN_WIDTH_RELATIVE, .height = SCREEN_HEIGHT_RELATIVE},
        draw_image.extent(), m_pixel_scaling.resolution_scaling,
        m_pixel_scaling.sprite_scaling);
}

void Renderer2D::resize(uint32_t width, uint32_t height) {
    m_resize_needed = true;
    m_new_size.width = width;
    m_new_size.height = height;
    m_pixel_scaling.resolution_scaling = util::get_resolution_scale(
        m_pixel_scaling.base_width, m_pixel_scaling.base_height, width, height);
    m_aspect_ratio = static_cast<double>(width) / height;
}

void Renderer2D::m_resize() {
    auto& draw_image = m_render_data.images.at("DrawImage");
    auto& depth_image = m_render_data.images.at("DepthImage");
    auto& post_process_set = m_render_data.descriptor_sets.at("PostProcessSet");
    auto& draw_image_sampler = m_render_data.samplers.at("DrawImageSampler");

    m_device.device().waitIdle();
    m_window_size = m_new_size;
    m_swapchain.resize_swapchain(m_device, m_window_size);
    draw_image.resize(m_device, {m_window_size.width, m_window_size.height, 1});
    depth_image.resize(m_device,
                       {m_window_size.width, m_window_size.height, 1});
    m_descriptor_pool.write_image_descriptor_set(
        m_device, post_process_set, vk::ImageLayout::eRenderingLocalRead,
        vk::DescriptorType::eInputAttachment, draw_image.image_view(),
        draw_image_sampler);
}

void Renderer2D::idle() {
    m_device.device().waitIdle();
    m_queue.idle();
}

Renderer2D::~Renderer2D() {
    m_device.device().waitIdle();
    for (auto& [key, buffer] : m_render_data.buffers) {
        buffer.destroy(m_device);
    }
    for (auto& [key, image] : m_render_data.images) {
        image.destroy(m_device);
    }
    for (auto& [key, sampler] : m_render_data.samplers) {
        m_device.device().destroySampler(sampler);
    }
    for (auto& [key, set] : m_render_data.descriptor_sets) {
        set.destroy(m_device);
    }
    for (auto& [key, pipeline] : m_render_data.pipelines) {
        pipeline.destroy(m_device);
    }
    m_descriptor_pool.destroy(m_device);
    m_sprite_registry.destroy(m_device);
    for (auto& frame : m_frames) {
        frame.destroy(m_device);
    }
    m_swapchain.destroy(m_device, m_instance);
    m_transfer_queue->destroy(m_device);
    m_queue.destroy(m_device);
    m_device.destroy();
    m_instance.destroy();
}
