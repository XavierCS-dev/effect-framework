#include "effect_vulkan/queue/frame.h"
#include "effect_vulkan/util/util.h"
#include <print>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

vk::CommandBuffer Frame::begin_recording() {
    if (m_free_cmds.empty()) {
        auto cmd_info = vk::CommandBufferAllocateInfo{}
                            .setCommandBufferCount(1)
                            .setCommandPool(m_pool)
                            .setLevel(vk::CommandBufferLevel::ePrimary);
        try {
            m_free_cmds = m_device.allocateCommandBuffers(cmd_info);
        } catch (vk::Result error) {
            effect::api::vulkan::check_result(error, "Frame::begin_recording()",
                                              true);
        }
    }
    m_current_cmd_buffer = m_free_cmds.back();
    m_free_cmds.pop_back();
    auto begin_info = vk::CommandBufferBeginInfo{};
    effect::api::vulkan::check_result(m_current_cmd_buffer.begin(&begin_info),
                                      "Frame::begin_recording()", true);
    return m_current_cmd_buffer;
}

void Frame::end_recording() {
    m_current_cmd_buffer.end();
    m_recorded_cmds.emplace_back(m_current_cmd_buffer);
    m_current_cmd_buffer = nullptr;
}

void Frame::reset() {
    if (m_current_cmd_buffer != nullptr) {
        std::println("Effect Vulkan (Frame::reset()): Attempt to reset command "
                     "buffer in recording state!");
        std::abort();
    }
    m_device.resetCommandPool(m_pool);
    for (auto buffer : m_recorded_cmds) {
        m_free_cmds.emplace_back(buffer);
    }
    m_recorded_cmds.clear();
}

uint64_t Frame::increment_semaphore() { return ++m_semaphore_target; }

void Frame::destroy() {
    reset();
    m_device.destroyCommandPool(m_pool);
    m_device.destroySemaphore(m_timeline_semaphore);
}
