#ifndef EFFECT_BUFFERS_H
#define EFFECT_BUFFERS_H

#include "immediate_submit.h"
#include "vk_mem_alloc.h"
#include "vulkan_handles.h"
#include <cstddef>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {

class AllocatedBuffer {
  private:
    vk::Buffer buffer;
    VmaAllocator allocator;
    VmaAllocation allocation;
    VmaAllocationInfo allocation_info;

  public:
    vk::Buffer get_buffer();
    VmaAllocation get_allocation();
    VmaAllocator get_allocator();
    VmaAllocationInfo get_allocation_info();
    void write(void *data, size_t length, VulkanHandles &handles,
               ImmediateSubmit &immediate_submut);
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
