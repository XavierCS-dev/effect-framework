#include "command_pool.h"
#include "commands_util.h"
#include "util.h"
#include "vulkan_handles.h"
#include <print>

using namespace effect;

void CommandPool::reset_buffers(VulkanHandles& handles) {
    // wait on timeline semaphore HOST SIDE to match the size of busy buffers
    // before proceeding.
    // Call this after submitting data needed for draw but before recording
    // draw command buffer

    auto wait_info = vk::SemaphoreWaitInfo{}
                         .setSemaphores(this->m_timeline_semaphore)
                         .setValues(this->m_semaphore_base_val);
    util::check_error(handles.device.waitSemaphores(&wait_info, UINT64_MAX),
                      "CommandPool::reset_buffers");
    handles.device.resetCommandPool(this->m_command_pool);
    for (auto pool : this->m_busy_buffers) {
        this->m_available_buffers.push(pool);
    }
    for (auto pool : this->m_staged_buffers) {
        this->m_available_buffers.push(pool);
        std::println("WARNING: BUFFERS STAGED BUT NOT SUBMITTED");
    }
    this->m_busy_buffers.clear();
    this->m_staged_buffers.clear();
}

// modify to use any available buffer, or allocate a new one if there aren't any
// available. Once written to, move to busy, only move back when call buffers
// are executed. timeline semaphore can be used to see how many buffers have
// been executed.
EffectError
CommandPool::record(std::function<EffectError(vk::CommandBuffer)> recording,
                    VulkanHandles& handles) {
    // get free command buffer
    vk::CommandBuffer command_buffer;
    if (!this->m_available_buffers.empty()) {
        command_buffer = this->m_available_buffers.front();
        // command buffer is just a vulkan handle, ie pointer, so copying the
        // address is fine, it is allocated elsewhere by vulkan
        this->m_available_buffers.pop();
    } else {
        command_buffer =
            allocate_command_buffers(handles.device, this->m_command_pool, 1,
                                     vk::CommandBufferLevel::ePrimary)[0];
    }

    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);

    command_buffer.begin(begin_info);
    auto res = recording(command_buffer);
    command_buffer.end();

    this->m_busy_buffers.push_back(command_buffer);
    return res;
}

uint32_t CommandPool::buffer_count() {
    return this->m_busy_buffers.size() + this->m_available_buffers.size() +
           this->m_staged_buffers.size();
}

// SUBMIT ALL STAGING BUFFERS, then move them to busy
EffectError CommandPool::submit(VulkanHandles& handles,
                                vk::PipelineStageFlagBits2 stage_flags) {
    auto wait_semaphore =
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(this->m_timeline_semaphore)
            .setStageMask(vk::PipelineStageFlagBits2::eAllGraphics)
            .setDeviceIndex(0)
            .setValue(this->m_semaphore_base_val);
    auto semaphore_val = this->m_semaphore_base_val + 1;
    auto signal_semaphore =
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(this->m_timeline_semaphore)
            .setStageMask(vk::PipelineStageFlagBits2::eAllGraphics)
            .setDeviceIndex(0)
            .setValue(semaphore_val);
    std::vector<vk::CommandBufferSubmitInfo> cmd_infos{};
    for (auto buffer : this->m_staged_buffers) {
        cmd_infos.push_back(vk::CommandBufferSubmitInfo{}
                                .setCommandBuffer(buffer)
                                .setDeviceMask(0));
    }
    auto submit_info = vk::SubmitInfo2{}
                           .setWaitSemaphoreInfos(wait_semaphore)
                           .setSignalSemaphoreInfos(signal_semaphore)
                           .setCommandBufferInfos(cmd_infos);
    handles.graphics_queue.queue.submit2(submit_info);
    this->m_semaphore_base_val = semaphore_val;
    for (auto buffer : this->m_staged_buffers) {
        this->m_busy_buffers.push_back(buffer);
    }
    this->m_staged_buffers.clear();
    return EffectError::Success;
}

void CommandPool::destroy(VulkanHandles& handles) {
    this->reset_buffers(handles);
    handles.device.destroySemaphore(this->m_timeline_semaphore);
    handles.device.destroyCommandPool(this->m_command_pool);
}
