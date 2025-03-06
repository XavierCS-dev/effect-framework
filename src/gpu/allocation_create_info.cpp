#include "allocation_create_info.h"

VmaAllocationCreateInfo AllocationCreateInfo::as_vma() {
    auto info = VmaAllocationCreateInfo{};
    info.flags = this->allocation_flags;
    info.usage = this->memory_usage;
    info.requiredFlags =
        static_cast<VkMemoryPropertyFlags>(this->required_flags);
    info.preferredFlags =
        static_cast<VkMemoryPropertyFlags>(this->preferred_flags);
    info.memoryTypeBits = this->memory_type;
    info.pool = this->pool;
    info.pUserData = this->user_data;
    info.priority = this->priority;
    return info;
}
