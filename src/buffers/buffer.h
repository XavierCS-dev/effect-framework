#ifndef EFFECT_BUFFER_H
#define EFFECT_BUFFER_H

#include "allocation_create_info.h"
#include "util_macros.h"
#include "vma.h"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_enums.hpp>

namespace effect {

class BufferWriter;

class Buffer {
  public:
    Buffer(vk::Buffer buffer, vk::MemoryPropertyFlags memory_properties,
           VmaMemoryUsage memory_usage, vk::BufferUsageFlags buffer_usages,
           vk::BufferCreateFlags create_flags, VmaAllocation allocation,
           VmaAllocationInfo allocation_info)
        : m_buffer{buffer}, m_memory_properties{memory_properties},
          m_memory_usage{memory_usage}, m_buffer_usage{buffer_usages},
          m_create_flags{create_flags}, m_allocation{allocation},
          m_allocation_info{allocation_info} {};

    GETTER(buffer)
    GETTER(allocation)
    GETTER_REF(allocation_info)
    void destroy(VmaAllocator allocator);

    friend class BufferWriter;

  private:
    vk::Buffer m_buffer;
    vk::MemoryPropertyFlags m_memory_properties;
    VmaMemoryUsage m_memory_usage;
    vk::BufferUsageFlags m_buffer_usage;
    vk::BufferCreateFlags m_create_flags;
    VmaAllocation m_allocation;
    VmaAllocationInfo m_allocation_info;
};
} // namespace effect
#endif
