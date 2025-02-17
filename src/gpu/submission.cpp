#include "submission.h"
#include "effect_debug.h"
#include "init.h"
#include "util.h"
#include "vulkan_handles.h"
#include <cstdint>
#include <print>
#include <unordered_map>
#include <vector>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

CommandPoolBuilder&
CommandPoolBuilder::set_queue_family_index(uint32_t queue_family_index) {
    this->queue_family_index = queue_family_index;
    return *this;
}

CommandPoolBuilder&
CommandPoolBuilder::set_flags(vk::CommandPoolCreateFlagBits flags) {
    this->flags = flags;
    return *this;
}

CommandPoolBuilder& CommandPoolBuilder::set_pnext(void* pnext) {
    this->pnext = pnext;
    return *this;
}

std::vector<vk::CommandBuffer>
CommandPoolBuilder::allocate_buffers(vk::CommandPool pool, vk::Device device) {
    // Current starting buffer count is 4...seems reasonable
    return allocate_command_buffers(device, pool, 4,
                                    vk::CommandBufferLevel::ePrimary);
}

CommandPool CommandPoolBuilder::build(vk::Device device) {
    auto semaphore_type_info =
        vk::SemaphoreTypeCreateInfo{}
            .setSemaphoreType(vk::SemaphoreType::eTimeline)
            .setInitialValue(0);
    auto semaphore_info =
        vk::SemaphoreCreateInfo{}.setFlags({}).setPNext(&semaphore_type_info);
    auto semaphore = device.createSemaphore(semaphore_info);
    auto command_pool_info = vk::CommandPoolCreateInfo{}
                                 .setFlags(this->flags)
                                 .setQueueFamilyIndex(this->queue_family_index)
                                 .setPNext(this->pnext);
    auto command_pool = device.createCommandPool(command_pool_info);
    auto buffers = this->allocate_buffers(command_pool, device);
    std::queue<vk::CommandBuffer> available_buffers{};
    for (auto buffer : buffers) {
        available_buffers.push(buffer);
    }

    return {semaphore, command_pool, available_buffers};
}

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
EffectError CommandPool::write_buffer(
    std::function<EffectError(vk::CommandBuffer)> recording,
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
    return this->m_busy_buffers.size() + this->m_available_buffers.size();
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
    auto semaphore_val =
        this->m_semaphore_base_val + this->m_staged_buffers.size();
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

std::vector<vk::CommandBuffer> allocate_command_buffers(
    vk::Device device, vk::CommandPool cmd_pool, uint32_t buffer_count,
    vk::CommandBufferLevel buffer_level, void* pnext = nullptr) {
    auto allocate_info = vk::CommandBufferAllocateInfo{}
                             .setLevel(buffer_level)
                             .setCommandBufferCount(buffer_count)
                             .setPNext(pnext)
                             .setCommandPool(cmd_pool);
    return device.allocateCommandBuffers(allocate_info);
}

void immediate_submit_cmd(
    std::function<void(vk::CommandBuffer command_buffer)>&& function,
    VulkanHandles& handles, ImmediateSubmit& immediate_submit) {
    util::check_error(handles.device.resetFences(1, &immediate_submit.fence),
                      "immediate_submit_cmd");
    immediate_submit.command_buffer.reset();
    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);

    // This is where the command buffer is recorded;
    immediate_submit.command_buffer.begin(begin_info);
    function(immediate_submit.command_buffer);
    immediate_submit.command_buffer.end();

    vk::CommandBufferSubmitInfo cmd_submit_info[1] = {
        init::command_buffer_submit_info(immediate_submit.command_buffer)};
    auto submit_info = init::submit_info(
        std::span<vk::CommandBufferSubmitInfo>{cmd_submit_info}, {}, {});
    handles.graphics_queue.queue.submit2(submit_info, immediate_submit.fence);
    util::check_error(handles.device.waitForFences(1, &immediate_submit.fence,
                                                   true, 999999999),
                      "immediate_submit_cmd");
}
