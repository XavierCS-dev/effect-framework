/* #include "effect_common/debug/debug_ui.hpp"
#include "effect_renderer/common.h"
#include "effect_renderer/primitives/draw_cmd.hpp"
#include "effect_renderer/primitives/render_node.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/rendering/render_context.h"
#include "effect_vulkan/scene/scene_renderer.h"
#include "effect_vulkan/synchronisation/barriers.h"
#include "imgui_impl_vulkan.h"
#include <cstdint>
#include <effect_renderer/renderer/renderer.hpp>
#include <optional>
#include <print>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::renderer;

void Renderer::idle() { m_device.device().waitIdle(); }

void Renderer::resize(uint32_t width, uint32_t height) {
    m_device.device().waitIdle();

    m_swapchain.resize_swapchain(m_device, vk::Extent2D{width, height});
    m_scene_data.resize_target_image(m_device, width, height);
    m_post_process_pool.write_image_descriptor_set(
        m_device, m_post_process_set, vk::ImageLayout::eRenderingLocalRead,
        vk::DescriptorType::eInputAttachment,
        m_scene_data.target_image().image_view(),
        m_scene_data.target_image().sampler());
    m_depth_image.resize(m_device, width, height);
    // TODO: Is this needed?
    begin_frame(m_frame_indices.frame_index);
}

std::pair<Instance, vk::SurfaceKHR> Renderer::destroy() {
    idle();
    m_transfer_queue->destroy(m_device);
    m_scene_data.destroy(m_device);
    m_queue.destroy(m_device);
    m_depth_image.destroy(m_device);
    m_data_writer.destroy(m_device);
    m_post_process_pipeline.destroy(m_device);
    for (auto& frame : m_frames) {
        frame.destroy(m_device);
    }
    auto surface = m_swapchain.surface();
    m_swapchain.destroy(m_device);
    m_post_process_pool.destroy(m_device);
    m_post_process_set.destroy(m_device);
    m_device.destroy();
    return {std::move(m_instance), surface};
}

void Renderer::begin_frame(uint64_t frame_index) {
    m_frame_indices = {.frame_index = frame_index,
                       .flight_index =
                           frame_index % api::vulkan::FRAMES_IN_FLIGHT};
    auto& current_frame = m_frames.at(m_frame_indices.flight_index);
    current_frame.wait_and_reset(m_device);
    m_transfer_queue->begin_frame(m_frame_indices.flight_index);
}

void Renderer::draw(std::span<DrawCmd> draws) {
    auto frame_num = m_frame_indices.flight_index;
    auto& current_frame = m_frames.at(frame_num);
    m_swapchain.next_image(m_device, current_frame, frame_num);

    auto cmd = current_frame.command_buffer();
    auto begin_info = vk::CommandBufferBeginInfo{};
    cmd.begin(begin_info);
    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eDrawImageUndefinedToDraw,
        m_scene_data.target_image().image(),
        m_scene_data.target_image().subresource_range());
    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eDepthImageUndefinedToDraw,
        m_depth_image.image(), m_depth_image.subresource_range());
    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eSwapchainUndefinedToDraw,
        current_frame.swapchain_image);
    auto render_ctx = api::vulkan::RenderContext::from_scene(
        m_device, m_scene_data, current_frame,
        m_scene_data.target_image().extent(), m_depth_image.image_view());

    auto scene_renderer = api::vulkan::SceneRenderer{render_ctx, cmd};
    scene_renderer.begin();
    scene_renderer.draw(draws);
    scene_renderer.end();

    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eDrawImageDrawToLocalRead,
        m_scene_data.target_image().image(),
        m_scene_data.target_image().subresource_range(),
        vk::DependencyFlagBits::eByRegion);

    // ====================================================================
    auto rendering_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(current_frame.swapchain_image_view)
            .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eDontCare)
            .setStoreOp(vk::AttachmentStoreOp::eStore);
    auto rendering_info =
        vk::RenderingInfo{}
            .setRenderArea(vk::Rect2D{vk::Offset2D{0, 0}, m_swapchain.extent()})
            .setLayerCount(1)
            .setColorAttachments(rendering_attachment_info);

    cmd.beginRendering(rendering_info);

    cmd.bindPipeline(vk::PipelineBindPoint::eGraphics,
                     m_post_process_pipeline.pipeline());
    cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                           m_post_process_pipeline.layout(), 0,
                           m_post_process_set.set, {});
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

    if (m_debug_ui) {
        auto& ui = m_debug_ui.value().get();
        ui.render(cmd);
    }

    cmd.endRendering();

    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eSwapchainDrawToPresent,
        current_frame.swapchain_image);
    cmd.end();
    m_queue.submit(m_device, current_frame, m_transfer_queue.get());
    m_swapchain.present(m_queue, m_device);
}

DebugUI Renderer::create_debug_ui(SDL_Window* window) {
    return DebugUI::build(
        DebugUIDesc{.instance = m_instance.instance(),
                    .physical_device = m_device.physical_device(),
                    .device = m_device.device(),
                    .queue_family = m_queue.queue_family(),
                    .queue = m_queue.queue(),
                    .window = window,
                    .target_format = m_swapchain.format(),
                    .depth_format = m_depth_image.format()});
}

void Renderer::destroy_debug_ui(DebugUI ui) {
    ui.destroy();
    m_device.device().destroyDescriptorPool(ui.m_descriptor_pool);
}

void Renderer::set_debug_ui(const DebugUI& ui) { m_debug_ui.emplace(ui); }

void Renderer::update_uniforms(const renderer::UniformData& uniform_data) {
    auto& current_frame = m_frames[m_frame_indices.flight_index];
    current_frame.write_uniform_data(m_device, *m_transfer_queue, uniform_data);
}

void Renderer::update_instances(
    std::span<renderer::RenderInstanceData> instance_data) {
    auto& frame = m_frames[m_frame_indices.flight_index];
    frame.write_instance_data(m_device, *m_transfer_queue, instance_data);
}

EfeSamplerID
Renderer::insert_sampler(const renderer::CombinedSampler& sampler) {
    return m_scene_data.insert_sampler(m_device, sampler);
}

EfeTextureID Renderer::insert_texture(const renderer::CombinedImage& image,
                                      EfeSamplerID sampler) {
    return m_scene_data.insert_texture(m_device, m_queue, m_data_writer, image,
                                       sampler);
}

EfeMaterialID
Renderer::insert_material(const renderer::CombinedMaterial& material) {
    return m_scene_data.insert_material(material);
}

void Renderer::insert_mesh(const renderer::CombinedMesh& mesh, EfeMeshID id) {
    m_scene_data.insert_mesh(m_device, m_queue, m_data_writer, mesh, id);
}

const Mesh& Renderer::get_mesh(EfeMeshID id) {
    return m_scene_data.get_mesh(id);
}

const Material& Renderer::get_material(EfeMaterialID id) {
    return m_scene_data.get_material(id);
}

void Renderer::export_buffer_data(DebugInfo& debug_info) {
    debug_info.instance_count = 0;
    debug_info.instance_buffer_size = 0;
} */
