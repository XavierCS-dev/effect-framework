#include "effect/image/image_data.h"
#include "effect/primitives/vertex.h"
#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/pipeline/push_constants.h"
#include "effect_vulkan/renderer/renderer.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include "effect_vulkan/synchronisation/barriers.h"
#include <array>
#include <cstring>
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
    m_device.device().destroyDescriptorSetLayout(m_cube_set.layout);
    m_grass_bottom.destroy(m_device);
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

void Renderer::init_data(effect::ImageData grass_bottom) {
    std::array<Vertex, 24> vertices = {
        // FRONT
        Vertex{{0.5, 0.5, 3.0}, {0.0, 1.0}},
        Vertex{{-0.5, 0.5, 3.0}, {1.0, 1.0}},
        Vertex{{-0.5, 1.5, 3.0}, {1.0, 0.0}},
        Vertex{{0.5, 1.5, 3.0}, {0.0, 0.0}},
        // BACK
        Vertex{{-0.5, 0.5, 4.0}, {0.0, 1.0}},
        Vertex{{0.5, 0.5, 4.0}, {1.0, 1.0}},
        Vertex{{0.5, 1.5, 4.0}, {1.0, 0.0}},
        Vertex{{-0.5, 1.5, 4.0}, {0.0, 0.0}},
        // TOP
        Vertex{{0.5, 0.5, 4.0}, {0.0, 1.0}},
        Vertex{{-0.5, 0.5, 4.0}, {1.0, 1.0}},
        Vertex{{-0.5, 0.5, 3.0}, {1.0, 0.0}},
        Vertex{{0.5, 0.5, 3.0}, {0.0, 0.0}},
        // BOTTOM
        Vertex{{0.5, 1.5, 3.0}, {0.0, 1.0}},
        Vertex{{-0.5, 1.5, 3.0}, {1.0, 1.0}},
        Vertex{{-0.5, 1.5, 4.0}, {1.0, 0.0}},
        Vertex{{0.5, 1.5, 4.0}, {0.0, 0.0}},
        // LEFT
        Vertex{{-0.5, 0.5, 3.0}, {0.0, 1.0}},
        Vertex{{-0.5, 0.5, 4.0}, {1.0, 1.0}},
        Vertex{{-0.5, 1.5, 4.0}, {1.0, 0.0}},
        Vertex{{-0.5, 1.5, 3.0}, {0.0, 0.0}},
        // RIGHT
        Vertex{{0.5, 0.5, 4.0}, {0.0, 1.0}},
        Vertex{{0.5, 0.5, 3.0}, {1.0, 1.0}},
        Vertex{{0.5, 1.5, 3.0}, {1.0, 0.0}},
        Vertex{{0.5, 1.5, 4.0}, {0.0, 0.0}},
    };
    std::array<uint32_t, 36> indices{};
    auto vertex_index = 0;
    for (auto i = 0; i < 36; i += 6) {
        indices[i + 0] = 0 + vertex_index;
        indices[i + 1] = 1 + vertex_index;
        indices[i + 2] = 2 + vertex_index;
        indices[i + 3] = 0 + vertex_index;
        indices[i + 4] = 2 + vertex_index;
        indices[i + 5] = 3 + vertex_index;
        vertex_index += 4;
    }
    m_buffer_writer.write_data_direct<Vertex>(m_device, vertices,
                                              m_vertex_buffer);
    m_buffer_writer.write_data_direct<uint32_t>(m_device, indices,
                                                m_index_buffer);
    // stb image uses 8 bit channels
    size_t data_size =
        grass_bottom.width * grass_bottom.height * grass_bottom.channels;
    auto staging_buffer = BufferBuilder{}
                              .set_buffer_type(BufferType::eStaging)
                              .set_initial_size(data_size)
                              .build(m_device);
    std::vector<unsigned char> data(grass_bottom.data,
                                    grass_bottom.data + data_size);

    m_buffer_writer.write_data_direct<unsigned char>(m_device, data,
                                                     staging_buffer);

    m_queue.instant_submit(m_device, [&](vk::CommandBuffer cmd) {
        auto subresource_range =
            vk::ImageSubresourceRange{}
                .setAspectMask(vk::ImageAspectFlagBits::eColor)
                .setBaseMipLevel(0)
                .setLevelCount(1)
                .setBaseArrayLayer(0)
                .setLayerCount(1);
        auto image_barrier =
            vk::ImageMemoryBarrier2{}
                .setSrcStageMask({})
                .setSrcAccessMask({})
                .setDstStageMask(vk::PipelineStageFlagBits2::eAllTransfer)
                .setDstAccessMask(vk::AccessFlagBits2::eTransferWrite)
                .setOldLayout(vk::ImageLayout::eUndefined)
                .setNewLayout(vk::ImageLayout::eTransferDstOptimal)
                .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setImage(m_grass_bottom.image())
                .setSubresourceRange(subresource_range);
        auto dependency_info =
            vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier);
        cmd.pipelineBarrier2(dependency_info);

        auto buffer_copy =
            vk::BufferImageCopy{}
                .setImageSubresource(
                    vk::ImageSubresourceLayers{}
                        .setAspectMask(vk::ImageAspectFlagBits::eColor)
                        .setBaseArrayLayer(0)
                        .setLayerCount(1)
                        .setMipLevel(0))
                .setImageExtent(vk::Extent3D{m_grass_bottom.extent().width,
                                             m_grass_bottom.extent().height,
                                             1});
        cmd.copyBufferToImage(staging_buffer.buffer(), m_grass_bottom.image(),
                              vk::ImageLayout::eTransferDstOptimal,
                              buffer_copy);

        auto image_barrier_after =
            vk::ImageMemoryBarrier2{}
                .setSrcStageMask(vk::PipelineStageFlagBits2::eAllTransfer)
                .setSrcAccessMask(vk::AccessFlagBits2::eTransferWrite)
                .setDstStageMask({})
                .setDstAccessMask({})
                .setOldLayout(vk::ImageLayout::eTransferDstOptimal)
                .setNewLayout(vk::ImageLayout::eShaderReadOnlyOptimal)
                .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setImage(m_grass_bottom.image())
                .setSubresourceRange(subresource_range);
        auto dependency_info_after =
            vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier_after);
        cmd.pipelineBarrier2(dependency_info_after);
    });

    staging_buffer.destroy(m_device);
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
    cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                           m_draw_pipeline.layout(), 0, m_cube_set.set, {});

    cmd.drawIndexed(36, 1, 0, 0, 0);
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
