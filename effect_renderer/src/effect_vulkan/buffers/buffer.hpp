#ifndef EFFECT_VULKAN_BUFFER_HPP
#define EFFECT_VULKAN_BUFFER_HPP

#include "effect_vulkan/common.hpp"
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
class Device;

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

BufferAllocation allocate_vk_buffer(const VmaAllocator& allocator,
                                    std::string_view buffer_name,
                                    BufferType buffer_type,
                                    const BufferAllocationInfo& allocation_info,
                                    size_t item_size);

struct UnmanagedBuffer {
    std::string name{};
    vk::Buffer buffer{nullptr};
    VmaAllocation allocation{nullptr};
    VmaAllocationInfo allocation_info{};
    VmaAllocationCreateInfo allocation_create_info{};
    BufferType buffer_type{};
    BufferAllocationInfo buffer_info{};
    bool host_visible{};
    size_t item_size{};
};

} // namespace effect::renderer::vulkan
#endif
