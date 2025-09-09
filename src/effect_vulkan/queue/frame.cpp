#include "effect_vulkan/queue/frame.h"
#include "effect_vulkan/util/util.h"
#include <print>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

vk::CommandBuffer Frame::get_cmd() { return m_command_buffer; }

void Frame::reset() { m_device.resetCommandPool(m_pool); }

uint64_t Frame::increment_semaphore() { return ++m_semaphore_target; }

void Frame::destroy() {
    reset();
    m_device.destroyCommandPool(m_pool);
    m_device.destroySemaphore(m_timeline_semaphore);
}
