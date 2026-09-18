#ifndef EFFECT_VULKAN_IMAGE_HPP
#define EFFECT_VULKAN_IMAGE_HPP

#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
#include <effect_common/debug/logger.hpp>
#include <effect_common/util/util_macros.hpp>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_structs.hpp>

namespace effect::renderer::vulkan {

class Device;

struct SampledImageDesc {
    uint32_t mip_levels{};
    vk::ImageAspectFlagBits aspect{};
    vk::Format format{};
    vk::Extent3D extent{};
};

struct ImageDesc {
    VmaMemoryUsage memory_usage{};
    uint32_t mip_levels{};
    vk::ImageAspectFlagBits aspect_mask{};
    vk::ImageUsageFlags usages{};
    vk::Format format{};
    vk::Extent3D extent{};
};

struct ImageInfo {
    VkImageCreateInfo create_info{};
    VmaAllocationCreateInfo allocation_info{};
    vk::ImageViewCreateInfo view_info{};
};

struct Image {
    vk::Image image{nullptr};
    vk::ImageView image_view{nullptr};
    VmaAllocation allocation{nullptr};
    vk::Extent2D extent{};
    vk::ImageSubresourceRange subresource_range{};
    vk::Format format{};
    vk::ImageLayout layout{};
    ImageInfo image_info{};
};

} // namespace effect::renderer::vulkan

#endif
