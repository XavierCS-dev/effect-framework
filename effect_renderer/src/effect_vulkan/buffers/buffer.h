#ifndef EFFECT_VULKAN_BUFFER_H
#define EFFECT_VULKAN_BUFFER_H

#include "effect_common/util/util_macros.hpp"
#include "effect_vulkan/common.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/queue/queue.h"
#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <cstdint>
#include <effect_renderer/common.h>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

class DataWriter;
template <typename T> class BufferAllocator;
class TransferQueue;

template <typename T> class UnmanagedBuffer {
  public:
    GETTER(buffer)
    GETTER(host_visible)
    GETTER(alive)

    UnmanagedBuffer(vk::Buffer buffer, VmaAllocation allocation,
                    VmaAllocationInfo allocation_info, BufferType buffer_type,
                    bool host_visible)
        : m_buffer{buffer}, m_allocation{allocation},
          m_allocation_info{allocation_info}, m_buffer_type{buffer_type},
          m_host_visible{host_visible} {}

    UnmanagedBuffer(const UnmanagedBuffer&) = delete;
    UnmanagedBuffer& operator=(const UnmanagedBuffer&) = delete;
    UnmanagedBuffer(UnmanagedBuffer&& other)
        : m_buffer{std::exchange(other.m_buffer, nullptr)},
          m_allocation{std::exchange(other.m_allocation, nullptr)},
          m_allocation_info{std::exchange(other.m_allocation_info, {})},
          m_allocation_create_info{std::move(other.m_allocation_create_info)},
          m_buffer_type{other.m_buffer_type},
          m_host_visible{other.m_host_visible},

          m_alive{std::exchange(other.m_alive, false)} {}
    ~UnmanagedBuffer() = default;

    size_t allocation_size();
    vk::DeviceAddress address(const Device& device) const;
    void destroy(const Device& device);

  private:
    // needed for realloc_no_copy
    UnmanagedBuffer& operator=(UnmanagedBuffer&& other) {
        m_buffer = std::exchange(other.m_buffer, nullptr);
        m_allocation = std::exchange(other.m_allocation, nullptr);
        m_allocation_info = std::move(other.m_allocation_info);
        m_allocation_create_info = std::move(other.m_allocation_create_info);
        m_buffer_type = other.m_buffer_type;
        m_host_visible = other.m_host_visible;
        m_alive = std::exchange(other.m_alive, false);

        return *this;
    }
    friend DataWriter;
    friend BufferAllocator<T>;
    friend TransferQueue;
    vk::Buffer m_buffer{};
    VmaAllocation m_allocation{};
    VmaAllocationInfo m_allocation_info{};
    VmaAllocationCreateInfo m_allocation_create_info{};
    BufferType m_buffer_type{};
    bool m_host_visible{};
    bool m_alive{true};
};

template <typename T> class ManagedBuffer {
  public:
    GETTER_REF_MUT(allocator)
    GETTER_EMBEDDED(buffer, buffer)
    GETTER_EMBEDDED(buffer, host_visible)
    GETTER_EMBEDDED(buffer, alive)
    GETTER_EMBEDDED(buffer, allocation_size)

    ManagedBuffer(UnmanagedBuffer<T> buffer, BufferAllocator<T> allocator)
        : m_buffer(std::move(buffer)), m_allocator{std::move(allocator)} {}

    UnmanagedBuffer<T>& unmanaged() { return m_buffer; }

    void destroy(const Device& device) { m_buffer.destroy(device); }

  private:
    friend DataWriter;
    friend BufferAllocator<T>;
    UnmanagedBuffer<T> m_buffer;
    BufferAllocator<T> m_allocator;
};

template <typename T> void UnmanagedBuffer<T>::destroy(const Device& device) {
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
vk::DeviceAddress UnmanagedBuffer<T>::address(const Device& device) const {
    auto buffer_address_info =
        vk::BufferDeviceAddressInfo{}.setBuffer(m_buffer);
    return device.device().getBufferAddress(&buffer_address_info);
}

template <typename T> size_t UnmanagedBuffer<T>::allocation_size() {
    return m_allocation_info.size;
}

} // namespace effect::api::vulkan
#endif
