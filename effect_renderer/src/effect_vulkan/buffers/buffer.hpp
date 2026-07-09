#ifndef EFFECT_VULKAN_BUFFER_HPP
#define EFFECT_VULKAN_BUFFER_HPP

#include "effect_vulkan/common.hpp"
#include "effect_vulkan/device/device.hpp"
#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::renderer::vulkan {

class DataWriter;
class TransferQueue;

class UnmanagedBuffer {
  public:
    vk::Buffer buffer() { return m_buffer; }
    bool host_visible() { return m_host_visible; }
    bool alive() { return m_alive; }
    size_t item_size() { return m_item_size; }

    UnmanagedBuffer(vk::Buffer buffer, VmaAllocation allocation,
                    VmaAllocationInfo allocation_info, BufferType buffer_type,
                    bool host_visible, size_t item_size)
        : m_buffer{buffer}, m_allocation{allocation},
          m_allocation_info{allocation_info}, m_buffer_type{buffer_type},
          m_host_visible{host_visible}, m_item_size{item_size} {}

    UnmanagedBuffer(const UnmanagedBuffer&) = delete;
    UnmanagedBuffer& operator=(const UnmanagedBuffer&) = delete;
    UnmanagedBuffer(UnmanagedBuffer&& other)
        : m_buffer{std::exchange(other.m_buffer, nullptr)},
          m_allocation{std::exchange(other.m_allocation, nullptr)},
          m_allocation_info{std::exchange(other.m_allocation_info, {})},
          m_allocation_create_info{std::move(other.m_allocation_create_info)},
          m_buffer_type{other.m_buffer_type},
          m_host_visible{other.m_host_visible},
          m_item_size{std::exchange(other.m_item_size, 0)},
          m_alive{std::exchange(other.m_alive, false)} {}
    UnmanagedBuffer& operator=(UnmanagedBuffer&& other) {
        std::swap(m_buffer, other.m_buffer);
        std::swap(m_allocation, other.m_allocation);
        std::swap(m_allocation_info, other.m_allocation_info);
        std::swap(m_allocation_create_info, other.m_allocation_create_info);
        std::swap(m_buffer_type, other.m_buffer_type);
        std::swap(m_host_visible, other.m_host_visible);
        std::swap(m_item_size, other.m_item_size);
        std::swap(m_alive, other.m_alive);
        return *this;
    }
    ~UnmanagedBuffer() = default;

    size_t allocation_size();
    size_t item_capacity();
    vk::DeviceAddress address(const Device& device) const;
    void destroy(const Device& device);

  private:
    // needed for realloc_no_copy
    friend DataWriter;
    friend TransferQueue;
    vk::Buffer m_buffer{};
    VmaAllocation m_allocation{};
    VmaAllocationInfo m_allocation_info{};
    VmaAllocationCreateInfo m_allocation_create_info{};
    BufferType m_buffer_type{};
    bool m_host_visible{};
    size_t m_item_size{};
    bool m_alive{true};
};

void UnmanagedBuffer::destroy(const Device& device) {
    if (!m_alive) {
        return;
    }
    vmaDestroyBuffer(device.allocator(), m_buffer, m_allocation);
    m_buffer = nullptr;
    m_allocation = {};
    m_allocation_info = {};
    m_alive = false;
    m_item_size = 0;
}

vk::DeviceAddress UnmanagedBuffer::address(const Device& device) const {
    auto buffer_address_info =
        vk::BufferDeviceAddressInfo{}.setBuffer(m_buffer);
    return device.device().getBufferAddress(&buffer_address_info);
}

size_t UnmanagedBuffer::allocation_size() { return m_allocation_info.size; }

size_t UnmanagedBuffer::item_capacity() {
    return m_allocation_info.size / m_item_size;
}

} // namespace effect::renderer::vulkan
#endif
