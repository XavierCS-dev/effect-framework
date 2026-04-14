#include "effect_renderer/renderer/vulkan_renderer2d.hpp"
#include "effect_vulkan/constants.hpp"
#include "effect_vulkan/synchronisation/barriers.hpp"
#include "effect_vulkan/util/util.hpp"
#include "vulkan/vulkan.hpp"
#include <print>
#include <vk_video/vulkan_video_codec_h264std.h>
#include <vulkan/vulkan_core.h>

using namespace effect::renderer::vulkan;

void Renderer2D::begin_frame(uint64_t frame_number) {
    m_frame_indices.frame_number = frame_number;
    m_frame_indices.frame_in_flight = frame_number % FRAMES_IN_FLIGHT;
    auto& current_frame = m_frames[m_frame_indices.frame_in_flight];
    current_frame.wait_and_reset(m_device);
    m_swapchain.next_image(m_device, current_frame,
                           m_frame_indices.frame_in_flight);
    auto cmd = current_frame.command_buffer();

    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
    cmd.begin(begin_info);
    insert_image_barrier(cmd, BarrierType::eSwapchainUndefinedToDraw,
                         current_frame.swapchain_image);

    auto clear_value = vk::ClearValue{}.setColor({0.51f, 0.78, 1.0, 1.0});
    auto colour_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(current_frame.swapchain_image_view)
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
}

void Renderer2D::end_frame() {
    auto& current_frame = m_frames[m_frame_indices.frame_in_flight];
    auto cmd = current_frame.command_buffer();
    cmd.endRendering();
    insert_image_barrier(cmd, BarrierType::eSwapchainDrawToPresent,
                         current_frame.swapchain_image);
    cmd.end();
    m_queue.submit_temporary(current_frame);
    m_swapchain.present(m_queue, m_device);
}
