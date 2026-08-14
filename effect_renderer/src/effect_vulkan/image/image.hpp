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

struct ImageDesc {
    std::string name{};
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
    std::string name{};
    vk::Image image{nullptr};
    vk::ImageView image_view{nullptr};
    VmaAllocation allocation{nullptr};
    vk::Extent2D extent{};
    vk::ImageSubresourceRange subresource_range{};
    vk::Format format{};
    ImageInfo image_info{};

    void resize(const Device& device, vk::Extent3D nextent);
};

} // namespace effect::renderer::vulkan

#endif
