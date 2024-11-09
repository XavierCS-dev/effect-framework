#ifndef EFFECT_BUFFERS_H
#define EFFECT_BUFFERS_H

#include "vk_mem_alloc.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {

struct AllocatedBuffer {
    vk::Buffer buffer;
    VmaAllocator allocator;
    VmaAllocation allocation;
    VmaAllocationInfo allocation_info;

    void destroy();
};

class AllocatedBufferBuilder {
  public:
    size_t allocation_size{};
    vk::BufferUsageFlags usage{};
    VmaMemoryUsage memory_usage{};
    VmaAllocator allocator{nullptr};

    AllocatedBufferBuilder &set_allocation_size(size_t allocation_size);
    AllocatedBufferBuilder &set_usage(vk::BufferUsageFlags usage);
    AllocatedBufferBuilder &set_memory_usage(VmaMemoryUsage memory_usage);
    AllocatedBufferBuilder &set_allocator(VmaAllocator allocator);

    AllocatedBuffer build();

  private:
};

} // namespace effect

#endif
