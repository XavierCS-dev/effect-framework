#include "effect_vulkan/device/device.h"

using namespace effect::api::vulkan;

void Device::destroy() {
    vmaDestroyAllocator(m_allocator);
    m_device.destroy();
}
