#include "VkBootstrap.h"
#include "effect_vulkan/device/device.h"

using namespace effect::api::vulkan;

void Device::destroy() {
    vmaDestroyAllocator(m_allocator);
    vkb::destroy_device(m_vkb_device);
}
