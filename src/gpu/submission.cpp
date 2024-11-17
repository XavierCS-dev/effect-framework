#include "submission.h"
#include "init.h"
#include "util.h"

using namespace effect;

void immediate_submit_cmd(
    std::function<void(vk::CommandBuffer command_buffer)> &&function,
    VulkanHandles &handles, ImmediateSubmit &immediate_submit) {
    util::check_error(handles.device.resetFences(1, &immediate_submit.fence),
                      "Engine2D::immediate_submit_cmd");
    immediate_submit.command_buffer.reset();
    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);

    // This is where the command buffer is recorded;
    immediate_submit.command_buffer.begin(begin_info);
    function(immediate_submit.command_buffer);
    immediate_submit.command_buffer.end();

    auto cmd_submit_info =
        init::command_buffer_submit_info(immediate_submit.command_buffer);
    auto submit_info = init::submit_info(&cmd_submit_info, nullptr, nullptr);
    handles.graphics_queue.queue.submit2(submit_info, immediate_submit.fence);
    util::check_error(handles.device.waitForFences(1, &immediate_submit.fence,
                                                   true, 999999999),
                      "Engine2D::immediate_submit_cmd");
}
