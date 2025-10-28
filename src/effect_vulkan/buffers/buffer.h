#ifndef EFFECT_VULKAN_BUFFER_H
#define EFFECT_VULKAN_BUFFER_H

#include "effect_vulkan/device/device.h"
#include "vk_mem_alloc.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

class BufferWriter;

class Buffer {
  public:
    Buffer(vk::Buffer buffer, VmaAllocation allocation,
           VmaAllocationInfo allocation_info)
        : m_buffer{buffer}, m_allocation{allocation},
          m_allocation_info{allocation_info} {}

    void realloc_no_copy(const Device& device, size_t size);
    void destroy(const Device& device);

  private:
    friend BufferWriter;
    vk::Buffer m_buffer{};
    VmaAllocation m_allocation{};
    VmaAllocationInfo m_allocation_info{};
};

} // namespace effect::api::vulkan

#endif
