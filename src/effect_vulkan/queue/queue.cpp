#include "effect_vulkan/queue/queue.h"
#include "effect/descriptors/renderpass_descriptors.h"
#include "effect/util/util.h"
#include "effect_vulkan/image/colour_attachment.h"
#include "effect_vulkan/image/depth_attachment.h"
#include "effect_vulkan/renderpass/renderpass.h"
#include "effect_vulkan/util/util.h"
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect::api::vulkan;

void Queue::destroy() {
    auto wait_info = vk::SemaphoreWaitInfo{}
                         .setSemaphores(m_timeline_semaphore)
                         .setValues(m_semaphore_target);
    auto wait_res = m_device.waitSemaphores(&wait_info, 999999999);
    effect::api::vulkan::check_result(wait_res, "Queue::destroy()", false);
    m_device.destroyCommandPool(m_cmd_pool);
    m_device.destroySemaphore(m_timeline_semaphore);
}

void Queue::submit() {

    std::vector<vk::CommandBufferSubmitInfo> cmd_infos{};
    cmd_infos.reserve(m_staged_cmd_buffers.size());
    for (auto cmd : m_staged_cmd_buffers) {
        cmd_infos.emplace_back(
            vk::CommandBufferSubmitInfo{}.setCommandBuffer(cmd).setDeviceMask(
                0));
    }

    // Wait semaphore may not be necessary
    /*
    auto semaphore_wait_info =
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(m_timeline_semaphore)
            .setDeviceIndex(0)
            .setValue(m_semaphore_target)
            .setStageMask(vk::PipelineStageFlagBits2::eTopOfPipe);
        */
    auto semaphore_signal_info =
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(m_render_semaphore != nullptr ? m_render_semaphore
                                                        : nullptr)
            .setDeviceIndex(0)
            .setStageMask(vk::PipelineStageFlagBits2::eAllCommands);

    auto submit_info = vk::SubmitInfo2{}
                           .setCommandBufferInfos(cmd_infos)
                           .setSignalSemaphoreInfos(semaphore_signal_info);

    try {
        m_queue.submit2(submit_info);
    } catch (vk::Result error) {
        effect::api::vulkan::check_result(error, "Queue::submit()", false);
    }
    for (auto cmd_buffer : m_staged_cmd_buffers) {
        m_submitted_cmd_buffers.emplace_back(cmd_buffer);
    }
    m_staged_cmd_buffers.clear();
}

RenderPass Queue::create_renderpass(effect::RenderPassDesc desc,
                                    ColourAttachment& colour_attachment) {
    // WARNING: THIS WILL WORK FOR NOW BUT WILL BREAK SOON AS IT RELIES US ONLY
    // USING CMD BUFFER FOR RENDERPASS
    for (auto cmd_buffer : m_submitted_cmd_buffers) {
        m_cmd_buffers.emplace_back(cmd_buffer);
    }
    m_submitted_cmd_buffers.clear();
    m_device.resetCommandPool(m_cmd_pool);

    auto function_source = "EFFECT VULKAN (Queue::create_renderpass())";
    vk::CommandBuffer cmd;
    if (m_cmd_buffers.size() == 0) {
        auto allocate_info = vk::CommandBufferAllocateInfo{}
                                 .setCommandPool(m_cmd_pool)
                                 .setCommandBufferCount(1)
                                 .setLevel(vk::CommandBufferLevel::ePrimary);
        std::vector<vk::CommandBuffer> cmd_buffers;
        try {
            cmd_buffers = m_device.allocateCommandBuffers(allocate_info);

        } catch (vk::Result error) {
            api::vulkan::check_result(error, function_source, true);
        }
        auto cmd = cmd_buffers[0];
        m_cmd_buffers.emplace_back(cmd);
    } else {
        cmd = m_cmd_buffers[m_cmd_buffers.size() - 1];
    }
    auto begin_info = vk::CommandBufferBeginInfo{};
    auto begin_res = cmd.begin(&begin_info);
    api::vulkan::check_result(begin_res, function_source, true);
    auto colour_info = effect::api::vulkan::as_vulkan(colour_attachment);
    auto rendering_info =
        vk::RenderingInfo{}
            .setRenderArea(effect::api::vulkan::as_vulkan(desc.render_area))
            .setLayerCount(1)
            .setViewMask(0)
            .setColorAttachments(colour_info);

    cmd.beginRendering(rendering_info);

    m_cmd_buffers.pop_back();
    if (colour_attachment.render_semaphore != nullptr) {
        m_render_semaphore = colour_attachment.render_semaphore;
    }
    return RenderPass{cmd};
}

void Queue::consume_renderpass(RenderPass&& renderpass) {
    renderpass.m_cmd.endRendering();
    renderpass.m_cmd.end();
    m_staged_cmd_buffers.emplace_back(renderpass.m_cmd);
}
