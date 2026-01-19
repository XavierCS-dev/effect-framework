#include "effect_debug/debug_ui_builder.h"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/rendering/render_context.h"
#include "effect_vulkan/scene/scene_data_builder.h"
#include "effect_vulkan/scene/scene_renderer.h"
#include "effect_vulkan/synchronisation/barriers.h"
#include "glm/ext/matrix_clip_space.hpp"
#include <effect_debug/debug_ui_builder.h>
#include <effect_renderer/renderer/renderer.hpp>
#include <optional>
#include <print>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::renderer;

void Renderer::idle() { m_device.device().waitIdle(); }

void Renderer::resize(SceneData& scene_data, uint32_t width, uint32_t height) {
    m_device.device().waitIdle();

    m_swapchain.resize_swapchain(m_device, vk::Extent2D{width, height});
    scene_data.resize_target_image(m_device, width, height);
    m_post_process_pool.write_image_descriptor_set(
        m_device, m_post_process_set, vk::ImageLayout::eRenderingLocalRead,
        vk::DescriptorType::eInputAttachment,
        scene_data.target_image().image_view(),
        scene_data.target_image().sampler());
    m_depth_image.resize(m_device, width, height);
}

std::pair<Instance, vk::SurfaceKHR> Renderer::destroy() {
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

void Renderer::begin_frame(uint64_t frame_index, SceneData& scene_data) {
    m_frame_indices = {.frame_index = frame_index,
                       .flight_index =
                           frame_index % api::vulkan::FRAMES_IN_FLIGHT};
    auto& current_frame = m_frames.at(m_frame_indices.flight_index);
    current_frame.wait_and_reset(m_device);
    scene_data.flush_transfers(m_device, m_queue, m_data_writer,
                               m_frame_indices.flight_index);
}

void Renderer::regenerate_draws(std::span<RenderNode> nodes,
                                SceneData& scene_data) {
    for (auto& node : nodes) {
        node.draws.clear();
#ifndef NDEBUG
        assert(scene_data.meshes().contains(node.mesh));
        assert(scene_data.instances().contains(node.instance_block));
        auto& mesh_data = scene_data.meshes().get(node.mesh).value().get();
        auto& render_instance =
            scene_data.instances().get(node.instance_block).value().get();
#else
        auto& mesh_data = (*scene_data.meshes().get(node.mesh)).get();
        auto& render_instance =
            (*scene_data.instances().get(node.instance_block)).get();
#endif
        for (auto& surface : mesh_data.surfaces) {
#ifndef NDEBUG
            assert(scene_data.materials().contains(surface.material));
            auto& material =
                scene_data.materials().get(surface.material).value().get();
#else
            auto& material =
                (*scene_data.materials().get(surface.material)).get();
#endif
#ifndef NDEBUG
            assert(scene_data.textures().contains_texture(material.texture));
            assert(scene_data.textures().contains_sampler(material.sampler));
#endif
            node.draws.emplace_back(
                surface.index_count, render_instance.count,
                surface.index_offset, surface.vertex_offset,
                render_instance.first_instance,
                FragmentPushConstants{
                    static_cast<uint32_t>(material.texture.index),
                    static_cast<uint32_t>(material.sampler.index)});
        }
    }
}

void Renderer::draw(std::span<RenderNode> render_nodes, SceneData& scene_data) {
    auto frame_num = m_frame_indices.flight_index;
    auto& current_frame = m_frames.at(frame_num);
    m_swapchain.next_image(m_device, current_frame, frame_num);

    auto cmd = current_frame.command_buffer();
    auto begin_info = vk::CommandBufferBeginInfo{};
    cmd.begin(begin_info);
    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eDrawImageUndefinedToDraw,
        scene_data.target_image().image(),
        scene_data.target_image().subresource_range());
    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eDepthImageUndefinedToDraw,
        m_depth_image.image(), m_depth_image.subresource_range());
    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eSwapchainUndefinedToDraw,
        current_frame.swapchain_image);
    auto render_ctx = api::vulkan::RenderContext::from_scene(
        m_device, scene_data, scene_data.target_image().extent(),
        m_depth_image.image_view(), frame_num);

    auto scene_renderer = api::vulkan::SceneRenderer{render_ctx, cmd};
    scene_renderer.begin();
    for (const auto& node : render_nodes) {
        scene_renderer.draw(node.draws);
    }
    scene_renderer.end();

    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eDrawImageDrawToLocalRead,
        scene_data.target_image().image(),
        scene_data.target_image().subresource_range(),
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
    m_queue.submit(current_frame);
    m_swapchain.present(m_queue, m_device);
}

SceneData Renderer::allocate_scene_data(uint32_t target_width,
                                        uint32_t target_height) {
    auto scene_data = api::vulkan::SceneDataBuilder{}
                          .set_target_format(vk::Format::eR8G8B8A8Srgb)
                          .set_target_extent({target_width, target_height})
                          .build(m_device);
    m_post_process_pool.write_image_descriptor_set(
        m_device, m_post_process_set, vk::ImageLayout::eRenderingLocalRead,
        vk::DescriptorType::eInputAttachment,
        scene_data.target_image().image_view(),
        scene_data.target_image().sampler());
    auto projection_matrix = glm::perspective(
        glm::radians(60.0f), static_cast<float>(target_width) / target_height,
        10000.0f, 0.1f);

    glm::mat4 view_matrix =
        glm::lookAtLH(glm::vec3{0.0f, 0.0f, -10.0f},
                      glm::vec3{0.0f, 0.0f, 1.0f}, glm::vec3{0.0f, 1.0f, 0.0f});

    auto uniform_data = effect::renderer::UniformData{};
    uniform_data.projection_matrix = projection_matrix;
    uniform_data.view_matrix = view_matrix;
    scene_data.update_uniforms(m_device, m_queue, m_data_writer, uniform_data,
                               m_frame_indices.flight_index);
    return scene_data;
}

void Renderer::destroy_scene_data(SceneData data) { data.destroy(m_device); }

DebugUI Renderer::create_debug_ui(SDL_Window* window) {
    return DebugUIBuilder{}
        .set_physical_device(m_device.physical_device())
        .set_device(m_device.device())
        .set_instance(m_instance.instance())
        .set_queue(m_queue.queue())
        .set_queue_family(m_queue.queue_family())
        .set_target_format(m_swapchain.format())
        .set_depth_format(m_depth_image.format())
        .set_window(window)
        .build();
}

void Renderer::destroy_debug_ui(DebugUI ui) { ui.destroy(m_device); }

void Renderer::set_debug_ui(const DebugUI& ui) { m_debug_ui.emplace(ui); }
