#ifndef EFFECT_VULKAN_BUFFER_H
#define EFFECT_VULKAN_BUFFER_H

#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/queue/queue.h"
#include "vk_mem_alloc.h"
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

struct MemoryBlock {
    uint64_t element_offset;
    uint64_t element_count;
};

class DataWriter;

template <typename T> class Buffer {
  public:
    GETTER(buffer)
    GETTER(end)
    GETTER(end_bytes)
    GETTER(host_visible)
    GETTER(alive)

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
          m_end{other.m_end}, m_host_visible{other.m_host_visible},
          m_free_blocks{other.m_free_blocks},
          m_alive{std::exchange(other.m_alive, false)} {}
    ~Buffer() = default;

    void realloc_no_copy(const Device& device, size_t elements);
    void realloc(const Device& device, const Queue& queue, size_t elements);
    void allocate_range(MemoryBlock range);
    void free_range(MemoryBlock range);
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
        m_end = other.m_end;
        m_host_visible = other.m_host_visible;
        m_free_blocks = other.m_free_blocks;
        m_alive = std::exchange(other.m_alive, false);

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
    // The first element beyond the end of the last valid block written
    uint64_t m_end{};
    bool m_host_visible{};
    std::vector<MemoryBlock> m_free_blocks{};
    bool m_alive{true};
};

template <typename T> void Buffer<T>::destroy(const Device& device) {
    if (!m_alive) {
        return;
    }
    vmaDestroyBuffer(device.allocator(), m_buffer, m_allocation);
    m_buffer = nullptr;
    m_allocation = {};
    m_allocation_info = {};
    m_alive = false;
}

template <typename T>
void Buffer<T>::realloc_no_copy(const Device& device, size_t elements) {
    auto buffer_type = m_buffer_type;
    auto new_buffer = BufferBuilder<T>{}
                          .set_initial_size(elements * sizeof(T))
                          .set_buffer_type(buffer_type)
                          .build(device);
    destroy(device);
    *this = std::move(new_buffer);
}

template <typename T>
vk::DeviceAddress Buffer<T>::address(const Device& device) const {
    auto buffer_address_info =
        vk::BufferDeviceAddressInfo{}.setBuffer(m_buffer);
    return device.device().getBufferAddress(&buffer_address_info);
}

template <typename T>
void Buffer<T>::realloc(const Device& device, const Queue& queue,
                        size_t elements) {
    assert(elements * sizeof(T) > m_allocation_info.size &&
           "Shrinking buffers must be done via defragmentation");
    auto new_buffer = BufferBuilder<T>{}
                          .set_buffer_type(m_buffer_type)
                          .set_initial_size(elements * sizeof(T))
                          .build(device);
    queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
        auto buffer_copy =
            vk::BufferCopy2{}.setSrcOffset(0).setDstOffset(0).setSize(
                m_allocation_info.size);
        auto copy_info = vk::CopyBufferInfo2{}
                             .setSrcBuffer(m_buffer)
                             .setDstBuffer(new_buffer.m_buffer)
                             .setRegions(buffer_copy);
        cmd.copyBuffer2(copy_info);
    });

    new_buffer.m_end_bytes = m_end_bytes;
    new_buffer.m_end = m_end;
    destroy(device);
    *this = std::move(new_buffer);
};

} // namespace effect::api::vulkan

#endif
