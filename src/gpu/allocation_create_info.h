#ifndef EFFECT_ALLOCATION_CREATE_INFO_H
#define EFFECT_ALLOCATION_CREATE_INFO_H

#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>

struct AllocationCreateInfo {
    AllocationCreateInfo&
    set_allocatation_flags(VmaAllocationCreateFlags flags);
    AllocationCreateInfo& set_memory_usage(VmaMemoryUsage usage);
    /// Guaranteed memory flags
    AllocationCreateInfo&
    set_required_memory_flags(vk::MemoryPropertyFlags flags);
    /// Not guaranteed
    AllocationCreateInfo&
    set_preferred_memory_flags(vk::MemoryPropertyFlags flags);
    AllocationCreateInfo& set_memory_type(uint32_t memory_type_bits);
    /// Optional, don't set for default pool
    AllocationCreateInfo& set_pool(VmaPool pool);
    /// Optional
    AllocationCreateInfo& set_user_data(void* user_data);
    /// Optional
    AllocationCreateInfo& set_priority(float priority);
    VmaAllocationCreateInfo as_vma();

    VmaAllocationCreateFlags allocation_flags{};
    VmaMemoryUsage memory_usage{};
    vk::MemoryPropertyFlags required_flags{};
    vk::MemoryPropertyFlags preferred_flags{};
    uint32_t memory_type{};
    VmaPool pool{VK_NULL_HANDLE}; // Unsure if necessary
    void* user_data{};
    float priority{};
};

#endif
