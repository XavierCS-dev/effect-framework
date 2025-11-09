#include "effect/debug/logger.h"
#include "effect_vulkan/queue/queue.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect::api::vulkan;

void Queue::submit(Frame& frame) const {

    // WARNING: According to vulkan guide by khronos, all should have the colour
    // attachment output stage mask
    //
    // WARNING: ending the command buffer is up to the frame, and not the
    // responsibility of queue

    auto wait_semaphore_info =
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(frame.acquire_semaphore)
            .setStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput);

    // timeline semaphore is waited on by the frame cpu side at the start of the
    // frame, and the current value should have already been waited on by now,
    // so this should be okay
    frame.increment_semaphore();
    // Ensure copies are stored and not dangling lvalue references
    std::vector<vk::SemaphoreSubmitInfo> signal_semaphore_infos = {
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(frame.timeline_semaphore())
            .setValue(frame.semaphore_target())
            .setStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput),
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(frame.render_semaphore)
            .setStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)};
    auto cmd_submit_info =
        vk::CommandBufferSubmitInfo{}.setCommandBuffer(frame.command_buffer());
    auto submit_info = vk::SubmitInfo2{}
                           .setCommandBufferInfos(cmd_submit_info)
                           .setSignalSemaphoreInfos(signal_semaphore_infos)
                           .setWaitSemaphoreInfos(wait_semaphore_info);
    try {
        m_queue.submit2(submit_info);
    } catch (std::exception const& error) {
        effect::log_err(error.what(), std::source_location::current(), true);
    }
}

void Queue::idle() const { m_queue.waitIdle(); }
