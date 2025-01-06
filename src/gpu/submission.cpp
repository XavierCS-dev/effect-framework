#include "effect_debug.h"
#include "init.h"
#include "submission.h"
#include "util.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

void CommandPool::reset_buffers(VulkanHandles &handles) {
    handles.device.resetCommandPool(command_pool);
}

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
