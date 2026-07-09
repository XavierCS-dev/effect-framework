#include "effect_vulkan/buffers/buffer.hpp"

using namespace effect::renderer::vulkan;

void UnmanagedBuffer::destroy(const Device& device) {
    if (!m_alive) {
        return;
    }
    vmaDestroyBuffer(device.allocator(), m_buffer, m_allocation);
    m_buffer = nullptr;
    m_allocation = {};
    m_allocation_info = {};
    m_alive = false;
    m_item_size = 0;
}

vk::DeviceAddress UnmanagedBuffer::address(const Device& device) const {
    auto buffer_address_info =
        vk::BufferDeviceAddressInfo{}.setBuffer(m_buffer);
    return device.device().getBufferAddress(&buffer_address_info);
}

size_t UnmanagedBuffer::allocation_size() { return m_allocation_info.size; }

size_t UnmanagedBuffer::item_capacity() {
    return m_allocation_info.size / m_item_size;
}
