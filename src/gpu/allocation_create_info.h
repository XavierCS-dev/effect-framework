#ifndef EFFECT_ALLOCATION_CREATE_INFO_H
#define EFFECT_ALLOCATION_CREATE_INFO_H

#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_enums.hpp>

struct AllocationCreateInfo {
    AllocationCreateInfo&
    set_allocatation_flags(VmaAllocationCreateFlags flags);
    AllocationCreateInfo& set_memory_usage(VmaMemoryUsage usage);
    AllocationCreateInfo&
    set_required_memory_flags(vk::MemoryPropertyFlags flags);
    AllocationCreateInfo&
    set_preferred_memory_flags(vk::MemoryPropertyFlags flags);
    AllocationCreateInfo& set_memory_type(uint32_t memory_type_bits);
    AllocationCreateInfo& set_pool(VmaPool pool);
    AllocationCreateInfo& set_user_data(void* user_data);
    AllocationCreateInfo& set_priority(float priority);

    VmaAllocationCreateFlags allocation_flags{};
    VmaMemoryUsage memory_usage{};
    vk::MemoryPropertyFlags required_flags{};
    vk::MemoryPropertyFlags preferred_flags{};
    uint32_t memory_type{};
    VmaPool pool{nullptr}; // Unsure if necessary
    void* user_data{};
    float priority{};
};

#endif
