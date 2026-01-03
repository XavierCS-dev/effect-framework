#ifndef EFFECT_VULKAN_BUFFER_H
#define EFFECT_VULKAN_BUFFER_H

#include "effect_vulkan/common.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/queue/queue.h"
#include "vk_mem_alloc.h"
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

class DataWriter;

class Buffer {
  public:
    GETTER(buffer)
    GETTER(end_bytes)
    GETTER(size)
    GETTER(host_visible)

    Buffer(vk::Buffer buffer, VmaAllocation allocation,
           VmaAllocationInfo allocation_info, BufferType buffer_type,
           bool host_visible)
        : m_buffer{buffer}, m_allocation{allocation},
          m_allocation_info{allocation_info}, m_buffer_type{buffer_type},
          m_host_visible{host_visible} {}

    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;
    Buffer(Buffer&& other)
        : m_buffer{std::exchange(other.m_buffer, nullptr)},
          m_allocation{std::exchange(other.m_allocation, nullptr)},
          m_allocation_info{std::exchange(other.m_allocation_info, {})},
          m_allocation_create_info{std::move(other.m_allocation_create_info)},
          m_buffer_type{other.m_buffer_type}, m_end_bytes{other.m_end_bytes},
          m_size{other.m_size}, m_host_visible{other.m_host_visible} {}
    ~Buffer() = default;

    void realloc_no_copy(const Device& device, size_t size);
    void realloc(const Device& device, const Queue& queue, size_t size);
    vk::DeviceAddress address(const Device& device) const;
    void destroy(const Device& device);

  private:
    // needed for realloc_no_copy
    Buffer& operator=(Buffer&& other) {
        m_buffer = std::exchange(other.m_buffer, nullptr);
        m_allocation = std::exchange(other.m_allocation, nullptr);
        m_allocation_info = std::move(other.m_allocation_info);
        m_allocation_create_info = std::move(other.m_allocation_create_info);
        m_buffer_type = other.m_buffer_type;
        m_end_bytes = other.m_end_bytes;
        m_size = other.m_size;
        m_host_visible = other.m_host_visible;

        return *this;
    }
    friend DataWriter;
    vk::Buffer m_buffer{};
    VmaAllocation m_allocation{};
    VmaAllocationInfo m_allocation_info{};
    VmaAllocationCreateInfo m_allocation_create_info{};
    BufferType m_buffer_type{};
    // The first byte beyond the end of the last valid block of data
    uint64_t m_end_bytes{};
    uint64_t m_size{}; // element count of what the buffer holds
    bool m_host_visible{};
};

} // namespace effect::api::vulkan

#endif
