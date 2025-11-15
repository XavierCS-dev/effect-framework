#include "effect/primitives/vertex.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/pipeline/push_constants.h"
#include "effect_vulkan/renderer/renderer.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include "effect_vulkan/synchronisation/barriers.h"
#include <array>
#include <print>

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void Renderer::idle() { m_device.device().waitIdle(); }

void Renderer::resize(uint32_t width, uint32_t height) {
    m_swapchain.resize_swapchain(m_device,
                                 vk::Extent2D{width = width, height = height});
}

std::pair<Instance, vk::SurfaceKHR> Renderer::destroy() {
    m_queue.destroy(m_device);
    m_depth_image.destroy(m_device);
    m_buffer_writer.destroy(m_device);
    m_vertex_buffer.destroy(m_device);
    m_index_buffer.destroy(m_device);
    m_draw_image.destroy(m_device);
    m_draw_pipeline.destroy(m_device);
    m_post_process_pipeline.destroy(m_device);
    m_device.device().destroyDescriptorSetLayout(m_draw_image_set.layout);
    m_descriptor_pool.destroy(m_device);
    for (auto& frame : m_frames) {
        frame.destroy(m_device);
    }
    auto surface = m_swapchain.surface();
    m_swapchain.destroy(m_device);
    m_device.destroy();
    return {std::move(m_instance), surface};
}

void Renderer::init_data() {
    std::array<Vertex, 16> vertices = {
        Vertex{{1.0, 0.0, 0.0, 1.0}, {0.5, 0.5, 3.0}},
        Vertex{{0.0, 1.0, 0.0, 1.0}, {-0.5, 0.5, 3.0}},
        Vertex{{0.0, 0.0, 1.0, 1.0}, {-0.5, 1.5, 3.0}},
        Vertex{{0.5, 0.5, 0.5, 1.0}, {0.5, 1.5, 3.0}},
        Vertex{{1.0, 0.0, 0.0, 1.0}, {0.5, 0.5, 4.0}},
        Vertex{{0.0, 1.0, 0.0, 1.0}, {-0.5, 0.5, 4.0}},
        Vertex{{0.0, 0.0, 1.0, 1.0}, {-0.5, 1.5, 4.0}},
        Vertex{{0.5, 0.5, 0.5, 1.0}, {0.5, 1.5, 4.0}},
        // BACK CUBE
        Vertex{{1.0, 0.0, 0.0, 1.0}, {1.0, 0.4, 3.5}},
        Vertex{{0.0, 1.0, 0.0, 1.0}, {0.0, 0.4, 3.5}},
        Vertex{{0.0, 0.0, 1.0, 1.0}, {0.0, 1.4, 3.5}},
        Vertex{{0.5, 0.5, 0.5, 1.0}, {1.0, 1.4, 3.5}},
        Vertex{{1.0, 0.0, 0.0, 1.0}, {1.0, 0.4, 4.5}},
        Vertex{{0.0, 1.0, 0.0, 1.0}, {0.0, 0.4, 4.5}},
        Vertex{{0.0, 0.0, 1.0, 1.0}, {0.0, 1.4, 4.5}},
        Vertex{{0.5, 0.5, 0.5, 1.0}, {1.0, 1.4, 4.5}},

    };
    std::array<uint32_t, 72> indices{
        0, 1, 2, 0, 2, 3, 4, 5, 1, 4, 1, 0, 4, 0, 3, 4, 3, 7, 1, 5, 6, 1, 6, 2,
        5, 4, 7, 5, 7, 6, 6, 7, 3, 6, 3, 2,
        // BACK CUBE
        8, 9, 10, 8, 10, 11, 12, 13, 9, 12, 9, 8, 12, 8, 11, 12, 11, 15, 9, 13,
        14, 9, 14, 10, 13, 12, 15, 13, 15, 14, 14, 15, 11, 14, 11, 10};
    m_buffer_writer.write_data_direct<Vertex>(m_device, vertices,
                                              m_vertex_buffer);
    m_buffer_writer.write_data_direct<uint32_t>(m_device, indices,
                                                m_index_buffer);
}

void Renderer::draw() {
    auto frame_num = m_frame % FRAMES_IN_FLIGHT;
    auto& current_frame = m_frames.at(frame_num);
    current_frame.wait_and_reset(m_device);
    m_swapchain.next_image(m_device, current_frame, frame_num);
    auto cmd = current_frame.command_buffer();
    auto begin_info = vk::CommandBufferBeginInfo{};
    cmd.begin(begin_info);
    auto clear_value = vk::ClearValue{}.setColor({0.0f, 0.0, 0.0, 1.0});
    api::vulkan::insert_barrier(cmd, BarrierType::eDrawImageUndefinedToDraw,
                                m_draw_image.image());
    api::vulkan::insert_barrier(cmd, BarrierType::eDepthImageUndefinedToDraw,
                                m_depth_image.image());

    auto depth_clear = vk::ClearValue{}.setDepthStencil(
        vk::ClearDepthStencilValue{}.setDepth(0.0));
    auto rendering_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(m_draw_image.image_view())
            .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eClear)
            .setStoreOp(vk::AttachmentStoreOp::eStore)
            .setClearValue(clear_value);
    auto depth_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(m_depth_image.image_view())
            .setImageLayout(vk::ImageLayout::eDepthAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eClear)
            .setStoreOp(vk::AttachmentStoreOp::eStore)
            .setClearValue(depth_clear);
    auto rendering_info = vk::RenderingInfo{}
                              .setRenderArea(vk::Rect2D{vk::Offset2D{0, 0},
                                                        m_draw_image.extent()})
                              .setLayerCount(1)
                              .setColorAttachments(rendering_attachment_info)
                              .setPDepthAttachment(&depth_attachment_info);
    cmd.beginRendering(rendering_info);
    cmd.bindPipeline(vk::PipelineBindPoint::eGraphics,
                     m_draw_pipeline.pipeline());
    // Flip viewport
    cmd.setViewport(0, vk::Viewport{}
                           .setX(0)
                           .setY(0)
                           .setMinDepth(0.0)
                           .setMaxDepth(1.0)
                           .setWidth(m_draw_image.extent().width)
                           .setHeight(m_draw_image.extent().height));
    cmd.setScissor(0, vk::Rect2D{vk::Offset2D{0, 0}, m_draw_image.extent()});
    const auto push_constants =
        PushConstants{m_projection, m_vertex_buffer.address(m_device)};
    cmd.pushConstants(m_draw_pipeline.layout(),
                      vk::ShaderStageFlagBits::eVertex, 0,
                      sizeof(PushConstants), &push_constants);
    cmd.bindIndexBuffer(m_index_buffer.buffer(), 0, vk::IndexType::eUint32);
    cmd.drawIndexed(36, 1, 0, 0, 0);
    cmd.drawIndexed(36, 1, 36, 8, 0);
    cmd.endRendering();

    api::vulkan::insert_barrier(cmd, BarrierType::eDrawImageDrawToSampled,
                                m_draw_image.image());

    // ====================================================================
    api::vulkan::insert_barrier(cmd, BarrierType::eSwapchainUndefinedToDraw,
                                current_frame.swapchain_image);
    rendering_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(current_frame.swapchain_image_view)
            .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eDontCare)
            .setStoreOp(vk::AttachmentStoreOp::eStore);
    rendering_info =
        vk::RenderingInfo{}
            .setRenderArea(vk::Rect2D{vk::Offset2D{0, 0}, m_swapchain.extent()})
            .setLayerCount(1)
            .setColorAttachments(rendering_attachment_info);
    cmd.beginRendering(rendering_info);
    cmd.bindPipeline(vk::PipelineBindPoint::eGraphics,
                     m_post_process_pipeline.pipeline());
    cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                           m_post_process_pipeline.layout(), 0,
                           m_draw_image_set.set, {});
    cmd.setViewport(0, vk::Viewport{}
                           .setX(0)
                           .setY(0)
                           .setMinDepth(0.0)
                           .setMaxDepth(1.0)
                           .setWidth(m_swapchain.extent().width)
                           .setHeight(m_swapchain.extent().height));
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
