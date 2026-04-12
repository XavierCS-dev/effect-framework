#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/queue/queue.hpp"
#include "effect_vulkan/util/util.hpp"
#include <functional>
#include <source_location>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect::renderer::vulkan;

void Queue::destroy(const Device& device) {
    device.device().destroyCommandPool(m_instant_pool);
}

void Queue::submit(const Device& device, Frame& frame,
                   const TransferQueue* transfer_queue) const {

    // WARNING: According to vulkan guide by khronos, all should have the colour
    // attachment output stage mask
    //
    // WARNING: ending the command buffer is up to the frame, and not the
    // responsibility of queue

    std::vector<vk::SemaphoreSubmitInfo> wait_semaphore_infos = {
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(frame.acquire_semaphore)
            .setStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)};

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
                           .setWaitSemaphoreInfos(wait_semaphore_infos);
    try {
        // Waiting on the semaphore GPU side caused synchronisation issues, so
        // waiting CPU side for transfer queue
        transfer_queue->wait_idle(device);
        m_queue.submit2(submit_info);
    } catch (std::exception const& error) {
        effect::log_err(error.what(), std::source_location::current(), true);
    }
}

void Queue::submit_temporary(Frame& frame) const {
    std::vector<vk::SemaphoreSubmitInfo> wait_semaphore_infos = {
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(frame.acquire_semaphore)
            .setStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)};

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
                           .setWaitSemaphoreInfos(wait_semaphore_infos);
    try {
        m_queue.submit2(submit_info);
    } catch (std::exception const& error) {
        effect::log_err(error.what(), std::source_location::current(), true);
    }
}

// Extremely poor for performance, but will do for now before descriptor
// indexing
void Queue::instant_submit(
    const Device& device,
    std::function<void(vk::CommandBuffer)> recording) const {
    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
    check_result(m_instant_cmd.begin(&begin_info),
                 std::source_location::current(), true);
    recording(m_instant_cmd);
    m_instant_cmd.end();
    device.device().waitIdle();
    auto cmd_info =
        vk::CommandBufferSubmitInfo{}.setCommandBuffer(m_instant_cmd);
    auto submit_info = vk::SubmitInfo2{}.setCommandBufferInfos(cmd_info);
    m_queue.submit2(submit_info);
    device.device().waitIdle();
    device.device().resetCommandPool(m_instant_pool);
}

void Queue::idle() const { m_queue.waitIdle(); }
