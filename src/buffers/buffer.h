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
    Buffer(vk::Buffer buffer, VmaAllocation allocation,
           VmaAllocationInfo allocation_info)
        : m_buffer{buffer}, m_allocation{allocation},
          m_allocation_info{allocation_info} {};

    GETTER(buffer)
    GETTER(allocation)
    GETTER_REF(allocation_info)
    void destroy(VmaAllocator allocator);

    friend class BufferWriter;

  private:
    vk::Buffer m_buffer;
    VmaAllocation m_allocation;
    VmaAllocationInfo m_allocation_info;
};
} // namespace effect
#endif
