#include "allocation_create_info.h"

AllocationCreateInfo&
AllocationCreateInfo::set_allocatation_flags(VmaAllocationCreateFlags flags) {
    this->allocation_flags = flags;
    return *this;
}

AllocationCreateInfo&
AllocationCreateInfo::set_memory_usage(VmaMemoryUsage usage) {
    this->memory_usage = usage;
    return *this;
}

AllocationCreateInfo&
AllocationCreateInfo::set_required_memory_flags(vk::MemoryPropertyFlags flags) {
    this->required_flags = flags;
    return *this;
}

AllocationCreateInfo& AllocationCreateInfo::set_preferred_memory_flags(
    vk::MemoryPropertyFlags flags) {
    this->preferred_flags = flags;
    return *this;
}

AllocationCreateInfo&
AllocationCreateInfo::set_memory_type(uint32_t memory_type_bits) {
    this->memory_type = memory_type_bits;
    return *this;
}

AllocationCreateInfo& AllocationCreateInfo::set_pool(VmaPool pool) {
    this->pool = pool;
    return *this;
}

AllocationCreateInfo& AllocationCreateInfo::set_user_data(void* user_data) {
    this->user_data = user_data;
    return *this;
}

AllocationCreateInfo& AllocationCreateInfo::set_priority(float priority) {
    this->priority = priority;
    return *this;
}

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
