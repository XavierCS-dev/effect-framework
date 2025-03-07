#ifndef EFFECT_ALLOCATION_CREATE_INFO_H
#define EFFECT_ALLOCATION_CREATE_INFO_H

#include "util_macros.h"
#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>

struct AllocationCreateInfo {
    SETTER(VmaAllocationCreateFlags, allocation_flags, flags)
    SETTER(VmaMemoryUsage, memory_usage, usage)
    /// Guaranteed memory flags
    SETTER(vk::MemoryPropertyFlags, required_flags, flags)
    /// Not guaranteed
    SETTER(vk::MemoryPropertyFlags, preferred_flags, flags)
    SETTER(uint32_t, memory_type, memory_type)
    /// Optional, don't set for default pool
    SETTER(VmaPool, pool, pool)
    /// Optional
    SETTER(void*, user_data, user_data)
    /// Optional
    SETTER(float, priority, priority)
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
