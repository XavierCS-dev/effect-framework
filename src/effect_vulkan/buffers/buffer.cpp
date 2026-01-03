#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/device/device.h"
#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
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

void Buffer::realloc(const Device& device, const Queue& queue, size_t size) {
    auto new_buffer = BufferBuilder{}
                          .set_buffer_type(m_buffer_type)
                          .set_initial_size(size)
                          .build(device);
    queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
        auto buffer_copy =
            vk::BufferCopy2{}.setSrcOffset(0).setDstOffset(0).setSize(
                m_allocation_info.size);
        auto copy_info = vk::CopyBufferInfo2{}
                             .setSrcBuffer(m_buffer)
                             .setDstBuffer(new_buffer.m_buffer)
                             .setRegions(buffer_copy);
        cmd.copyBuffer2(copy_info);
    });

    new_buffer.m_end_bytes = m_end_bytes;
    new_buffer.m_size = m_size;
    destroy(device);
    *this = std::move(new_buffer);
};
