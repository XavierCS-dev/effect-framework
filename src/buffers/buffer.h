#ifndef EFFECT_BUFFER_H
#define EFFECT_BUFFER_H

#include "allocation_create_info.h"
#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_enums.hpp>

namespace effect {

class Buffer {
  public:
    Buffer(vk::Buffer buffer, VmaAllocation allocation,
           VmaAllocationInfo allocation_info)
        : buffer{buffer}, allocation{allocation},
          allocation_info{allocation_info} {};

  private:
    vk::Buffer buffer;
    VmaAllocation allocation;
    VmaAllocationInfo allocation_info;
};

class BufferBuilder {
  public:
    Buffer build(VmaAllocator allocator);

    BufferBuilder& set_next(void* next);
    BufferBuilder& set_create_flags(vk::BufferCreateFlags flags);
    BufferBuilder& set_size(vk::DeviceSize size);
    BufferBuilder& set_usage_flags(vk::BufferUsageFlags flags);
    BufferBuilder& set_sharing_mode(vk::SharingMode sharing_mode);
    BufferBuilder& set_queue_family_indices(std::span<uint32_t> indices);
    BufferBuilder& set_allocation_create_info(AllocationCreateInfo info);

    void* next{};
    vk::BufferCreateFlags create_flags{};
    vk::DeviceSize size{};
    vk::BufferUsageFlags usage_flags{};
    vk::SharingMode sharing_mode{};
    std::span<uint32_t> queue_family_indices{};
    AllocationCreateInfo allocation_create_info{};

  private:
};

} // namespace effect
#endif
