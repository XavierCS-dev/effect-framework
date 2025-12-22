#include "effect/gltf/gltf_loader.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/data/load_data.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/pipeline/push_constants.h"
#include "effect_vulkan/renderer/renderer.h"
#include "effect_vulkan/rendering/draw_cmd.h"
#include "effect_vulkan/rendering/render_context.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include "effect_vulkan/synchronisation/barriers.h"

#include <array>
#include <iostream>
#include <print>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void Renderer::idle() { m_device.device().waitIdle(); }

void Renderer::resize(uint32_t width, uint32_t height) {
    m_swapchain.resize_swapchain(m_device,
                                 vk::Extent2D{width = width, height = height});
}

std::pair<Instance, vk::SurfaceKHR> Renderer::destroy() {
    m_queue.destroy(m_device);
    m_scene_data.destroy(m_device);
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

void Renderer::load_node(effect::GLTFLoader& loader, uint32_t node_idx) {
    std::cout << std::endl;

    m_loaded_node = load_gltf_node(m_device, m_queue, m_data_writer, loader,
                                   m_scene_data, node_idx);
}

void Renderer::draw() {
    auto frame_num = m_frame % FRAMES_IN_FLIGHT;
    auto& current_frame = m_frames.at(frame_num);
    current_frame.wait_and_reset(m_device);
    m_swapchain.next_image(m_device, current_frame, frame_num);
    auto cmd = current_frame.command_buffer();
    auto begin_info = vk::CommandBufferBeginInfo{};
    cmd.begin(begin_info);
    api::vulkan::insert_barrier(cmd, BarrierType::eDrawImageUndefinedToDraw,
                                m_scene_data.target_image.image());
    api::vulkan::insert_barrier(cmd, BarrierType::eDepthImageUndefinedToDraw,
                                m_depth_image.image());

    auto render_ctx = RenderContext{};
    render_ctx.render_area =
        vk::Rect2D{vk::Offset2D{0, 0}, m_scene_data.target_image.extent()};
    render_ctx.target_view = m_scene_data.target_image.image_view();
    render_ctx.depth_view = m_depth_image.image_view();
    render_ctx.viewport =
        vk::Viewport{}
            .setX(0)
            .setY(m_swapchain.extent().height)
            .setMinDepth(0.0)
            .setMaxDepth(1.0)
            .setWidth(m_swapchain.extent().width)
            .setHeight(-static_cast<int32_t>(m_swapchain.extent().height));
    render_ctx.scissor = vk::Rect2D{vk::Offset2D{0, 0}, m_swapchain.extent()};
    render_ctx.index_buffer = m_scene_data.index_buffer.buffer();
    render_ctx.instance_buffer = m_scene_data.instance_buffer.address(m_device);
    render_ctx.vertex_buffer = m_scene_data.vertex_buffer.address(m_device);
    render_ctx.pipeline = m_scene_data.pipeline.pipeline();
    render_ctx.pipeline_layout = m_scene_data.pipeline.layout();
    auto sets = std::vector{m_scene_data.scene_set.set,
                            m_scene_data.textures.descriptor_set().set};
    render_ctx.descriptor_sets = sets;
    render_ctx.draw_commands = m_loaded_node.draws;
    auto vpush =
        VertexPushConstants{m_scene_data.vertex_buffer.address(m_device),
                            m_scene_data.instance_buffer.address(m_device)};
    auto frag_push_0 = FragmentPushConstants{0, 0};
    auto frag_push_1 = FragmentPushConstants{1, 1};
    auto frag_push_2 = FragmentPushConstants{2, 2};
    auto fpush = std::array<FragmentPushConstants*, 3>{
        &frag_push_0, &frag_push_1, &frag_push_2};

    m_scene_renderer.draw(render_ctx, cmd, &vpush, fpush);

    api::vulkan::insert_barrier(cmd, BarrierType::eDrawImageDrawToSampled,
                                m_scene_data.target_image.image());

    // ====================================================================
    api::vulkan::insert_barrier(cmd, BarrierType::eSwapchainUndefinedToDraw,
                                current_frame.swapchain_image);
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
    cmd.endRendering();

    api::vulkan::insert_barrier(cmd, BarrierType::eSwapchainDrawToPresent,
                                current_frame.swapchain_image);
    cmd.end();
    m_queue.submit(current_frame);
    m_swapchain.present(m_queue, m_device);
    m_frame += 1;
}
