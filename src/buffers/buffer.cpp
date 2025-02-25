#include "buffer.h"
#include "allocation_create_info.h"
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

BufferBuilder& BufferBuilder::set_next(void* next) {
    this->next = next;
    return *this;
}

BufferBuilder& BufferBuilder::set_create_flags(vk::BufferCreateFlags flags) {
    this->create_flags = flags;
    return *this;
}

BufferBuilder& BufferBuilder::set_size(vk::DeviceSize size) {
    this->size = size;
    return *this;
}

BufferBuilder& BufferBuilder::set_usage_flags(vk::BufferUsageFlags flags) {
    this->usage_flags = flags;
    return *this;
}

BufferBuilder& BufferBuilder::set_sharing_mode(vk::SharingMode sharing_mode) {
    this->sharing_mode = sharing_mode;
    return *this;
}

BufferBuilder&
BufferBuilder::set_queue_family_indices(std::span<uint32_t> indices) {
    this->queue_family_indices = indices;
    return *this;
}

BufferBuilder&
BufferBuilder::set_allocation_create_info(AllocationCreateInfo info) {
    this->allocation_create_info = info;
    return *this;
}

Buffer BufferBuilder::build(VmaAllocator allocator) {
    auto buffer_info = static_cast<VkBufferCreateInfo>(
        vk::BufferCreateInfo{}
            .setFlags(this->create_flags)
            .setPNext(this->next)
            .setQueueFamilyIndices(this->queue_family_indices)
            .setSharingMode(this->sharing_mode)
            .setSize(this->size)
            .setUsage(this->usage_flags));
    auto allocation_create_info = this->allocation_create_info.as_vma();
    VkBuffer buffer;
    VmaAllocation allocation;
    VmaAllocationInfo allocation_info;
    vmaCreateBuffer(allocator, &buffer_info, &allocation_create_info, &buffer,
                    &allocation, &allocation_info);
    return Buffer{buffer, allocation, allocation_info};
}

vk::Buffer Buffer::buffer() { return this->m_buffer; }

VmaAllocation& Buffer::allocation() { return this->m_allocation; }

VmaAllocationInfo& Buffer::allocation_info() { return this->m_allocation_info; }

void Buffer::destroy(VmaAllocator allocator) {
    vmaDestroyBuffer(allocator, this->m_buffer, this->m_allocation);
}
