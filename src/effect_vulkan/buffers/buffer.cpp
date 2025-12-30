#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/device/device.h"
#include "vk_mem_alloc.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void Buffer::destroy(const Device& device) {
    vmaDestroyBuffer(device.allocator(), m_buffer, m_allocation);
}

void Buffer::realloc_no_copy(const Device& device, size_t size) {
    auto buffer_type = m_buffer_type;
    auto new_buffer = BufferBuilder{}
                          .set_initial_size(size)
                          .set_buffer_type(buffer_type)
                          .build(device);
    destroy(device);
    *this = std::move(new_buffer);
}

vk::DeviceAddress Buffer::address(const Device& device) const {
    auto buffer_address_info =
        vk::BufferDeviceAddressInfo{}.setBuffer(m_buffer);
    return device.device().getBufferAddress(&buffer_address_info);
}

void Buffer::realloc([[maybe_unused]] const Device& device,
                     [[maybe_unused]] const Queue& _queue,
                     [[maybe_unused]] size_t _size) {
    // instant submit needed.
    // create a new buffer.
    // Copy over with instant submit.
    // Copy over meta data
    // Destroy old allocations
    // Update allocation info
};
