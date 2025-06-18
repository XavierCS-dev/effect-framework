#include "effect_vulkan/queue/queue.h"
#include "effect/util/util.h"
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
            .setSemaphore(m_current_attachment.render_semaphore)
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
}
