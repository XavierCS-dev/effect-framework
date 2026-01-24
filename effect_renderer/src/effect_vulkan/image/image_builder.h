#ifndef EFFECT_VULKAN_IMAGE_BUILDER_H
#define EFFECT_VULKAN_IMAGE_BUILDER_H

#include "effect_common/util/util_macros.hpp"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/image.h"
#include "vk_mem_alloc.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class ImageBuilder {
  public:
    SETTER(VmaMemoryUsage, memory_usage, usage)
    SETTER(vk::ImageAspectFlagBits, aspect_mask, aspect_mask)
    SETTER(vk::ImageUsageFlags, usages, usages)
    SETTER(vk::Format, format, format)
    SETTER(vk::Extent3D, extent, extent)
    SETTER(uint32_t, mip_levels, levels)

    Image build(const Device& device);

    VmaMemoryUsage memory_usage{};
    uint32_t mip_levels{1};
    vk::ImageAspectFlagBits aspect_mask{};
    vk::ImageUsageFlags usages{};
    vk::Format format{};
    vk::Extent3D extent{};
};

} // namespace effect::api::vulkan

#endif
