#ifndef EFFECT_VULKAN_IMAGE_HPP
#define EFFECT_VULKAN_IMAGE_HPP

#include "effect_renderer/common.hpp"
#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
#include <cmath>
#include <effect_common/debug/logger.hpp>
#include <effect_common/util/util_macros.hpp>
#include <utility>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_structs.hpp>

namespace effect::renderer::vulkan {

class Device;

struct TextureDesc {
    uint32_t mip_levels{};
    vk::Format format{};
    vk::Extent3D extent{};
};

enum class ImageScalingMode {
    eAbsolute,
    eSwapchain,
};

struct ImageScaling {
    ImageScalingMode mode{};
    float scale_factor{};
};

struct ScaledImage {
    ImageID image{};
    float scale_factor{};
    uint32_t reference_id{};
};

constexpr uint32_t get_required_mip_levels(uint32_t image_width,
                                           uint32_t image_height) {
    return 1 + static_cast<uint32_t>(
                   std::log2(std::max(image_width, image_height)));
}

struct ImageDesc {
    VmaMemoryUsage memory_usage{};
    uint32_t mip_levels{};
    vk::ImageAspectFlagBits aspect_mask{};
    std::vector<ImageCapability> capabilities{};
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
    vk::Extent3D extent{};
    vk::ImageSubresourceRange subresource_range{};
    vk::Format format{};
    std::vector<ImageCapability> capabilities{};
    vk::ImageAspectFlagBits aspect{};
    uint32_t mip_levels{};
    VmaMemoryUsage memory_usage{};
};

} // namespace effect::renderer::vulkan

#endif
