#ifndef EFFECT_VULKAN_BUFFER_HPP
#define EFFECT_VULKAN_BUFFER_HPP

#include "effect_vulkan/common.hpp"
#include "effect_vulkan/device/device.hpp"
#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::renderer::vulkan {

class DataWriter;
class TransferQueue;
class GPUResources;

struct BufferDesc {
    std::string_view name;
    size_t initial_size{};
    BufferType type{};
    size_t item_size{};
};

struct BufferAllocationInfo {
    VkBufferCreateInfo buffer_info{};
    VmaAllocationCreateInfo allocation_info{};
};

struct BufferAllocation {
    vk::Buffer buffer{};
    VmaAllocation allocation{};
    VmaAllocationInfo allocation_info{};
    bool host_visible{};
};

BufferAllocation allocate_vk_buffer(const Device& device,
                                    std::string_view buffer_name,
                                    BufferType buffer_type,
                                    const BufferAllocationInfo& allocation_info,
                                    size_t item_size);

class UnmanagedBuffer {
  public:
    vk::Buffer buffer() { return m_buffer; }
    bool host_visible() { return m_host_visible; }
    bool alive() { return m_alive; }
    size_t item_size() { return m_item_size; }
    std::string_view name() { return m_name; }
    BufferAllocationInfo buffer_info() { return m_buffer_info; }

    UnmanagedBuffer(std::string name, vk::Buffer buffer,
                    VmaAllocation allocation, VmaAllocationInfo allocation_info,
                    BufferType buffer_type, BufferAllocationInfo buffer_info,
                    bool host_visible, size_t item_size)
        : m_name{std::move(name)}, m_buffer{buffer}, m_allocation{allocation},
          m_allocation_info{allocation_info}, m_buffer_type{buffer_type},
          m_buffer_info{std::move(buffer_info)}, m_host_visible{host_visible},
          m_item_size{item_size} {}

    UnmanagedBuffer(const UnmanagedBuffer&) = delete;
    UnmanagedBuffer& operator=(const UnmanagedBuffer&) = delete;
    UnmanagedBuffer(UnmanagedBuffer&& other)
        : m_name{std::exchange(other.m_name, "")},
          m_buffer{std::exchange(other.m_buffer, nullptr)},
          m_allocation{std::exchange(other.m_allocation, nullptr)},
          m_allocation_info{std::exchange(other.m_allocation_info, {})},
          m_allocation_create_info{std::move(other.m_allocation_create_info)},
          m_buffer_type{other.m_buffer_type},
          m_buffer_info{std::exchange(other.m_buffer_info, {})},
          m_host_visible{other.m_host_visible},
          m_item_size{std::exchange(other.m_item_size, 0)},
          m_alive{std::exchange(other.m_alive, false)} {}
    UnmanagedBuffer& operator=(UnmanagedBuffer&& other) {
        std::swap(m_name, other.m_name);
        std::swap(m_buffer, other.m_buffer);
        std::swap(m_allocation, other.m_allocation);
        std::swap(m_allocation_info, other.m_allocation_info);
        std::swap(m_allocation_create_info, other.m_allocation_create_info);
        std::swap(m_buffer_type, other.m_buffer_type);
        std::swap(m_buffer_info, other.m_buffer_info);
        std::swap(m_host_visible, other.m_host_visible);
        std::swap(m_item_size, other.m_item_size);
        std::swap(m_alive, other.m_alive);
        return *this;
    }
    ~UnmanagedBuffer() = default;

    static UnmanagedBuffer build(const Device& device, const BufferDesc& desc);

    size_t allocation_size();
    size_t item_capacity();
    vk::DeviceAddress address(const Device& device) const;
    void destroy(const Device& device);

  private:
    // needed for realloc_no_copy
    friend DataWriter;
    friend TransferQueue;
    friend GPUResources;
    std::string m_name{};
    vk::Buffer m_buffer{};
    VmaAllocation m_allocation{};
    VmaAllocationInfo m_allocation_info{};
    VmaAllocationCreateInfo m_allocation_create_info{};
    BufferType m_buffer_type{};
    BufferAllocationInfo m_buffer_info{};
    bool m_host_visible{};
    size_t m_item_size{};
    bool m_alive{true};
};

} // namespace effect::renderer::vulkan
#endif
