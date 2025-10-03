#include "effect_vulkan/frame/frame.h"
#include "effect_vulkan/util/util.h"
#include <print>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void Frame::reset(vk::Device device) { device.resetCommandPool(m_pool); }

uint64_t Frame::increment_semaphore() { return ++m_semaphore_target; }

void Frame::destroy(vk::Device device) {
    reset(device);
    device.destroyCommandPool(m_pool);
    device.destroySemaphore(m_timeline_semaphore);
}
