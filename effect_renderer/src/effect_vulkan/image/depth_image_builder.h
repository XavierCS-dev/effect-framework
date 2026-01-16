#ifndef EFFECT_IMAGE_BUILDER_H
#define EFFECT_IMAGE_BUILDER_H

#include "effect_renderer/util/util_macros.hpp"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/depth_image.h"
#include "effect_vulkan/image/image.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class DepthImageBuilder {
  public:
    SETTER(vk::Extent2D, extent, extent)

    vk::Extent2D extent{};
    DepthImage build(const Device& device);

    static Image get_image_only(const Device& device, uint32_t width,
                                uint32_t height);

  private:
};

} // namespace effect::api::vulkan

#endif
