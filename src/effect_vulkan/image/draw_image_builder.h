#ifndef EFFECT_VULKAN_DRAW_IMAGE_BUILDER
#define EFFECT_VULKAN_DRAW_IMAGE_BUILDER

#include "effect/util/util_macros.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/draw_image.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class DrawImageBuilder {
  public:
    SETTER(vk::Extent2D, extent, extent)
    SETTER(vk::Filter, filtering, filter)
    SETTER(vk::Format, format, format)

    vk::Extent2D extent{};
    const vk::Format format{vk::Format::eR8G8B8A8Srgb};
    vk::Filter filtering{};

    DrawImage build(const Device& device);
};

} // namespace effect::api::vulkan

#endif
