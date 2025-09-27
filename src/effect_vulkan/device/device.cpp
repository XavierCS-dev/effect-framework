#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/image.h"

using namespace effect::api::vulkan;

void Device::destroy() {
    vmaDestroyAllocator(m_allocator);
    m_device.destroy();
}
