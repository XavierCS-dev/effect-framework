#include "VkBootstrap.h"
#include "effect_vulkan/device/device.hpp"
#include <vulkan/vulkan.hpp>

using namespace effect::renderer::vulkan;

vk::DeviceAddress
Device::get_buffer_address(const UnmanagedBuffer& buffer) const {
    auto buffer_address_info =
        vk::BufferDeviceAddressInfo{}.setBuffer(buffer.buffer());
    return m_device.getBufferAddress(&buffer_address_info);
}

void Device::destroy() {
    vmaDestroyAllocator(m_allocator);
    vkb::destroy_device(m_vkb_device);
}
