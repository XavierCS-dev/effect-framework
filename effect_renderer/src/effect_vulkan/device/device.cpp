#include "VkBootstrap.h"
#include "effect_vulkan/device/device.hpp"

using namespace effect::renderer::vulkan;

void Device::destroy() {
    vmaDestroyAllocator(m_allocator);
    vkb::destroy_device(m_vkb_device);
}
