#ifndef EFFECT_BUFFER_H
#define EFFECT_BUFFER_H

#include "allocation_create_info.h"
#include "util_macros.h"
#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_enums.hpp>

namespace effect {

class BufferWriter;

class Buffer {
  public:
    Buffer(vk::Buffer buffer, VmaAllocation allocation,
           VmaAllocationInfo allocation_info)
        : m_buffer{buffer}, m_allocation{allocation},
          m_allocation_info{allocation_info} {};

    vk::Buffer buffer();
    VmaAllocation& allocation();
    VmaAllocationInfo& allocation_info();
    void destroy(VmaAllocator allocator);

    friend class BufferWriter;

  private:
    vk::Buffer m_buffer;
    VmaAllocation m_allocation;
    VmaAllocationInfo m_allocation_info;
};

class BufferBuilder {
  public:
    Buffer build(VmaAllocator allocator);

    SETTER(void*, next, next)
    SETTER(vk::BufferCreateFlags, create_flags, flags)
    SETTER(vk::DeviceSize, size, size);
    SETTER(vk::BufferUsageFlags, usage_flags, flags)
    SETTER(vk::SharingMode, sharing_mode, sharing_mode)
    SETTER(std::span<uint32_t>, queue_family_indices, indices)
    SETTER(AllocationCreateInfo, allocation_create_info, info)

    void* next{};
    vk::BufferCreateFlags create_flags{};
    vk::DeviceSize size{};
    vk::BufferUsageFlags usage_flags{};
    vk::SharingMode sharing_mode{};
    std::span<uint32_t> queue_family_indices{};
    AllocationCreateInfo allocation_create_info{};
};

} // namespace effect
#endif
