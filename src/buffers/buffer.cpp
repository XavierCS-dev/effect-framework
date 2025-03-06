#include "buffer.h"
#include "allocation_create_info.h"
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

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
