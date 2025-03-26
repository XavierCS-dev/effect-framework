#include "command_pool.h"
#include "commands_util.h"
#include "util.h"
#include "vulkan_handles.h"
#include <cstdint>
#include <print>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

void CommandPool::reset_buffers(VulkanHandles& handles) {
    // wait on timeline semaphore HOST SIDE to match the size of busy buffers
    // before proceeding.
    // Call this after submitting data needed for draw but before recording
    // draw command buffer

    // ISSUE I think there is a problem here
    auto wait_info = vk::SemaphoreWaitInfo{}
                         .setSemaphores(this->m_timeline_semaphore)
                         .setValues(this->m_semaphore_base);
    util::check_error(handles.device.waitSemaphores(&wait_info, UINT64_MAX),
                      "CommandPool::reset_buffers");
    handles.device.resetCommandPool(this->m_command_pool);
    for (auto pool : this->m_submitted_buffers) {
        this->m_free_buffers.emplace_back(pool);
    }
    for (auto pool : this->m_written_buffers) {
        this->m_free_buffers.emplace_back(pool);
        std::println("WARNING: BUFFERS WRITTEN TO BUT NOT SUBMITTED");
    }
    this->m_submitted_buffers.clear();
    this->m_written_buffers.clear();
}

// modify to use any available buffer, or allocate a new one if there aren't any
// available. Once written to, move to busy, only move back when call buffers
// are executed. timeline semaphore can be used to see how many buffers have
// been executed.
EffectError
CommandPool::record(std::function<EffectError(vk::CommandBuffer)> recording,
                    VulkanHandles& handles,
                    std::span<vk::SemaphoreSubmitInfo> semaphores) {
    // get free command buffer
    vk::CommandBuffer command_buffer;
    if (!this->m_free_buffers.empty()) {
        command_buffer = this->m_free_buffers.back();
        // command buffer is just a vulkan handle, ie pointer, so copying the
        // address is fine, it is allocated elsewhere by vulkan
        this->m_free_buffers.pop_back();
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

    this->m_written_buffers.push_back(command_buffer);
    this->m_additional_waits.insert(this->m_additional_waits.end(),
                                    semaphores.begin(), semaphores.end());
    return res;
}

uint32_t CommandPool::buffer_count() {
    return this->m_submitted_buffers.size() + this->m_free_buffers.size() +
           this->m_written_buffers.size();
}

// SUBMIT ALL STAGING BUFFERS, then move them to busy
EffectError CommandPool::submit(VulkanHandles& handles,
                                vk::PipelineStageFlagBits2 stage_flags) {
    auto semaphore_val = this->m_semaphore_base + 1;
    auto timeline_submit = vk::TimelineSemaphoreSubmitInfo{}
                               .setWaitSemaphoreValues(this->m_semaphore_base)
                               .setSignalSemaphoreValues(semaphore_val);
    auto wait_semaphore =
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(this->m_timeline_semaphore)
            .setStageMask(vk::PipelineStageFlagBits2::eAllGraphics)
            .setDeviceIndex(0)
            .setValue(this->m_semaphore_base);
    this->m_additional_waits.emplace_back(wait_semaphore);
    auto signal_timeline_semaphore =
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(this->m_timeline_semaphore)
            .setStageMask(vk::PipelineStageFlagBits2::eAllGraphics)
            .setDeviceIndex(0)
            .setValue(semaphore_val);

    // CAN'T USE TIMLEINE FOR PRESENTING
    // HOWEVER, THIS IS CAUSING ISSUES AS IT IS NEVER UNSIGNALLED
    // FIGURE OUT PROPER SIGNALLING HERE
    auto signal_semaphore =
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(this->m_semaphore)
            .setStageMask(vk::PipelineStageFlagBits2::eAllGraphics)
            .setDeviceIndex(0);

    std::array<vk::SemaphoreSubmitInfo, 2> signals = {signal_timeline_semaphore,
                                                      signal_semaphore};
    std::vector<vk::CommandBufferSubmitInfo> cmd_infos{};
    for (auto buffer : this->m_written_buffers) {
        cmd_infos.push_back(vk::CommandBufferSubmitInfo{}
                                .setCommandBuffer(buffer)
                                .setDeviceMask(0));
    }
    auto submit_info = vk::SubmitInfo2{}
                           .setWaitSemaphoreInfos(this->m_additional_waits)
                           .setSignalSemaphoreInfos(signals)
                           .setCommandBufferInfos(cmd_infos);

    handles.graphics_queue.queue.submit2(submit_info);
    this->m_semaphore_base = semaphore_val;
    for (auto buffer : this->m_written_buffers) {
        this->m_submitted_buffers.push_back(buffer);
    }
    this->m_written_buffers.clear();
    this->m_additional_waits.clear();
    return EffectError::Success;
}

void CommandPool::destroy(VulkanHandles& handles) {
    this->reset_buffers(handles);
    handles.device.destroySemaphore(this->m_semaphore);
    handles.device.destroySemaphore(this->m_timeline_semaphore);
    handles.device.destroyCommandPool(this->m_command_pool);
}
