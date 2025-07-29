#include "effect/descriptors/descriptors.h"
#include "effect/descriptors/renderpass_descriptors.h"
#include "effect/util/util.h"
#include "effect_vulkan/image/depth_attachment.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/renderpass/renderpass.h"
#include "effect_vulkan/util/util.h"
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect::api::vulkan;

void Queue::destroy() {
    for (auto frame : m_frames) {
        frame.destroy();
    }
}

Frame& Queue::m_current_frame() { return m_frames[m_frame % MAX_FRAMES]; }

void Queue::submit() {

    auto& frame = m_current_frame();
    frame.end_recording();
    auto cmd_info = vk::CommandBufferSubmitInfo{}
                        .setCommandBuffer(frame.command_buffer())
                        .setDeviceMask(0);

    // INFO: You are working rewriting the code to submit only the renderpass
    // cmd for now, and use the FiF

    auto semaphore_wait_info =
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(m_acquire_semaphore)
            .setDeviceIndex(0)
            .setStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput);

    auto semaphore_signal_info =
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(m_render_semaphore)
            .setDeviceIndex(0)
            .setStageMask(vk::PipelineStageFlagBits2::eAllCommands);

    auto semaphore_signal_info_timeline =
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(frame.timeline_semaphore())
            .setValue(frame.increment_semaphore())
            .setDeviceIndex(0)
            .setStageMask(vk::PipelineStageFlagBits2::eAllCommands);

    auto signal_infos = {semaphore_signal_info, semaphore_signal_info_timeline};

    auto submit_info = vk::SubmitInfo2{}
                           .setWaitSemaphoreInfos(semaphore_wait_info)
                           .setCommandBufferInfos(cmd_info)
                           .setSignalSemaphoreInfos(signal_infos);

    try {
        m_queue.submit2(submit_info);
    } catch (vk::Result error) {
        effect::api::vulkan::check_result(error, "Queue::submit()", false);
    }
    m_frame = (m_frame + 1) % MAX_FRAMES;
}

RenderPass Queue::create_renderpass(effect::RenderPassDesc desc,
                                    RenderAttachment& colour_attachment) {
    // WARNING: THIS WILL WORK FOR NOW BUT WILL BREAK SOON AS IT RELIES US ONLY
    // USING CMD BUFFER FOR RENDERPASS ONL

#ifndef NDEBGUG
    if (!colour_attachment.usages().test(
            static_cast<uint64_t>(RenderAttachmentUsage::OutputAttachment))) {
        std::println("Queue::create_renderpass(): Render Attachment missing "
                     "OutputAttachment usage bit!");
        std::abort();
    }
#endif

    auto& frame = m_current_frame();
    vk::Semaphore current_semaphore = frame.timeline_semaphore();
    uint64_t semaphore_target = frame.semaphore_target();
    auto wait_info = vk::SemaphoreWaitInfo{}
                         .setSemaphores(current_semaphore)
                         .setValues(semaphore_target);
    auto wait_res = m_device.waitSemaphores(&wait_info, 999999999);
    effect::api::vulkan::check_result(wait_res, "Queue::submit()", true);

    frame.reset();

    m_render_semaphore = colour_attachment.render_semaphore();
    m_acquire_semaphore = colour_attachment.acquire_semaphore();

    auto renderpass_cmd = frame.begin_recording();

    auto subresource_range = vk::ImageSubresourceRange{}
                                 .setAspectMask(vk::ImageAspectFlagBits::eColor)
                                 .setBaseArrayLayer(0)
                                 .setBaseMipLevel(0)
                                 .setLayerCount(1)
                                 .setLevelCount(1);
    auto image_memory_barrier =
        vk::ImageMemoryBarrier2{}
            .setSrcStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .setDstStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .setDstAccessMask(vk::AccessFlagBits2::eColorAttachmentWrite)
            .setOldLayout(vk::ImageLayout::eUndefined)
            .setNewLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setImage(colour_attachment.image().image())
            .setSubresourceRange(subresource_range);
    auto dependency_info =
        vk::DependencyInfo{}.setImageMemoryBarriers(image_memory_barrier);
    renderpass_cmd.pipelineBarrier2(dependency_info);

    auto colour_info =
        static_cast<vk::RenderingAttachmentInfo>(colour_attachment);

    auto rendering_info =
        vk::RenderingInfo{}
            .setRenderArea(effect::api::vulkan::as_vulkan(desc.render_area))
            .setLayerCount(1)
            .setViewMask(0)
            .setColorAttachments(colour_info);

    renderpass_cmd.beginRendering(rendering_info);

    if (colour_attachment.render_semaphore() != nullptr) {
        m_render_semaphore = colour_attachment.render_semaphore();
    } else {
        std::println("Render semaphore invalid!");
        std::abort();
    }
    return RenderPass{renderpass_cmd, colour_attachment.image().image()};
}

void Queue::consume_renderpass(RenderPass&& renderpass) {
    renderpass.m_cmd.endRendering();
    auto subresource_range = vk::ImageSubresourceRange{}
                                 .setAspectMask(vk::ImageAspectFlagBits::eColor)
                                 .setBaseArrayLayer(0)
                                 .setBaseMipLevel(0)
                                 .setLayerCount(1)
                                 .setLevelCount(1);
    // Perhaps have a switch here that checks some value somewhere..to determine
    // if the colour attachment will be presented, as well as if it will be used
    // as an input
    vk::ImageMemoryBarrier2 image_memory_barrier;
    switch (renderpass.m_attachment_usage) {
    case effect::RenderingAttachmentUsage::Present:
        image_memory_barrier =
            vk::ImageMemoryBarrier2{}
                .setSrcStageMask(
                    vk::PipelineStageFlagBits2::eColorAttachmentOutput)
                .setSrcAccessMask(vk::AccessFlagBits2::eColorAttachmentWrite)
                .setDstStageMask(vk::PipelineStageFlagBits2::eBottomOfPipe)
                .setOldLayout(vk::ImageLayout::eColorAttachmentOptimal)
                .setNewLayout(vk::ImageLayout::ePresentSrcKHR)
                .setImage(renderpass.m_image)
                .setSubresourceRange(subresource_range);
        break;
    case effect::RenderingAttachmentUsage::InputAttachment:
        image_memory_barrier =
            vk::ImageMemoryBarrier2{}
                .setSrcStageMask(
                    vk::PipelineStageFlagBits2::eColorAttachmentOutput)
                .setSrcAccessMask(vk::AccessFlagBits2::eColorAttachmentWrite)
                .setDstStageMask(vk::PipelineStageFlagBits2::eFragmentShader)
                .setDstAccessMask(vk::AccessFlagBits2::eColorAttachmentRead)
                .setOldLayout(vk::ImageLayout::eColorAttachmentOptimal)
                .setNewLayout(vk::ImageLayout::eShaderReadOnlyOptimal)
                .setImage(renderpass.m_image)
                .setSubresourceRange(subresource_range);
        break;
    }
    auto dependency_info =
        vk::DependencyInfo{}.setImageMemoryBarriers(image_memory_barrier);
    renderpass.m_cmd.pipelineBarrier2(dependency_info);
}

void Queue::idle() { m_queue.waitIdle(); }
