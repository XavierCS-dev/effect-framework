#include "buffer_builder.h"
#include "allocation_create_info.h"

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
    auto allocation_create_info = VmaAllocationCreateInfo{};
    allocation_create_info.flags = this->allocation_flags;
    allocation_create_info.requiredFlags =
        static_cast<VkMemoryPropertyFlagBits>(this->property_flags);
    allocation_create_info.usage = this->memory_usage;
    VkBuffer buffer;
    VmaAllocation allocation;
    VmaAllocationInfo allocation_info;
    vmaCreateBuffer(allocator, &buffer_info, &allocation_create_info, &buffer,
                    &allocation, &allocation_info);
    return Buffer{buffer, allocation, allocation_info};
}
