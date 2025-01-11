#include "submission.h"
#include "effect_debug.h"
#include "init.h"
#include "util.h"
#include "vulkan_handles.h"
#include <unordered_map>
#include <vector>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

CommandPoolBuilder &
CommandPoolBuilder::set_queue_family_index(uint32_t queue_family_index) {
    this->queue_family_index = queue_family_index;
    return *this;
}

CommandPoolBuilder &
CommandPoolBuilder::set_flags(vk::CommandPoolCreateFlagBits flags) {
    this->flags = flags;
    return *this;
}

CommandPoolBuilder &CommandPoolBuilder::set_pnext(void *pnext) {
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
    std::vector<vk::CommandBuffer> busy_buffers{};

    return {semaphore, command_pool, busy_buffers, available_buffers};
}

void CommandPool::reset_buffers(VulkanHandles &handles) {
    handles.device.resetCommandPool(command_pool);
}

// modify to use any available buffer, or allocate a new one if there aren't any
// available
EffectError CommandPool::write_buffer(
    uint32_t index, std::function<EffectError(vk::CommandBuffer)> recording,
    VulkanHandles &handles) {

    auto command_buffer = command_buffers.at(index);
    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);

    command_buffer.begin(begin_info);
    auto res = recording(command_buffer);
    command_buffer.end();

    return res;
}

std::vector<vk::CommandBuffer> allocate_command_buffers(
    vk::Device device, vk::CommandPool cmd_pool, uint32_t buffer_count,
    vk::CommandBufferLevel buffer_level, void *pnext = nullptr) {
    auto allocate_info = vk::CommandBufferAllocateInfo{}
                             .setLevel(buffer_level)
                             .setCommandBufferCount(buffer_count)
                             .setPNext(pnext)
                             .setCommandPool(cmd_pool);
    return device.allocateCommandBuffers(allocate_info);
}

void immediate_submit_cmd(
    std::function<void(vk::CommandBuffer command_buffer)> &&function,
    VulkanHandles &handles, ImmediateSubmit &immediate_submit) {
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
