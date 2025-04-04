#include "buffer_writer.h"
#include "allocation_create_info.h"
#include "buffer.h"
#include "buffer_builder.h"
#include "command_pool.h"
#include "effect_debug.h"
#include "vma.h"
#include "vulkan_handles.h"
#include <print>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

void BufferWriter::write_data(BufferWriteDescriptor write,
                              VmaAllocator allocator, VulkanHandles& handles) {
    if (write.buffer_offset + write.size > write.dst.m_allocation_info.size) {
#ifndef NDEBUG
        if (write.dst.m_memory_properties !=
            vk::MemoryPropertyFlagBits::eHostVisible) {
            std::println("ERROR: BufferWriter::write_data(): Only host visible "
                         "copies are supported");
            std::abort();
        }
#endif
        auto size = write.dst.m_allocation_info.size * 2;
        this->resize_buffer(write.dst, allocator, handles, size);
    }
    vmaCopyMemoryToAllocation(allocator, write.data, write.dst.allocation(),
                              write.buffer_offset, write.size);
}

void BufferWriter::resize_buffer(Buffer& buffer, VmaAllocator allocator,
                                 VulkanHandles& handles, uint32_t new_size) {
    vmaDestroyBuffer(allocator, buffer.m_buffer, buffer.m_allocation);

    std::array<uint32_t, 1> queue_family = {
        handles.graphics_queue.queue_family};
    auto temp_buffer =
        BufferBuilder{}
            .set_queue_family_indices(queue_family)
            .set_allocation_flags(
                VmaAllocationCreateFlagBits::VMA_ALLOCATION_CREATE_MAPPED_BIT)
            .set_property_flags(buffer.m_memory_properties)
            .set_memory_usage(buffer.m_memory_usage)
            .set_usage_flags(buffer.m_buffer_usage)
            .set_create_flags(buffer.m_create_flags)
            .set_size(new_size)
            .build(allocator);
    buffer.m_allocation = temp_buffer.m_allocation;
    buffer.m_allocation_info = temp_buffer.m_allocation_info;
    buffer.m_buffer = temp_buffer.m_buffer;
}
