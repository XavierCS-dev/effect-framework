#ifndef EFFECT_VULKAN_DEPTH_IMAGE_HPP
#define EFFECT_VULKAN_DEPTH_IMAGE_HPP

#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
#include <effect_common/util/util_macros.hpp>
#include <utility>
#include <vulkan/vulkan.hpp>

namespace effect::renderer::vulkan {

struct DepthImageDesc {
    const Device& device;
    vk::Extent2D extent{};
};

struct DepthImageSamplerDesc {
    const Device& device;
};

class DepthImage {
  public:
    static Image build_image(const DepthImageDesc& desc);
    static vk::Sampler build_sampler(const DepthImageSamplerDesc& desc);
};
} // namespace effect::renderer::vulkan

#endif
