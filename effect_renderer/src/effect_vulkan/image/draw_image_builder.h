#ifndef EFFECT_VULKAN_DRAW_IMAGE_BUILDER
#define EFFECT_VULKAN_DRAW_IMAGE_BUILDER
#include "effect_renderer/util/util_macros.hpp"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/draw_image.h"
#include "effect_vulkan/image/image.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class DrawImageBuilder {
  public:
    SETTER(vk::Extent2D, extent, extent)
    SETTER(vk::Filter, filtering, filter)

    vk::Extent2D extent{};
    const vk::Format format{vk::Format::eR8G8B8A8Srgb};
    vk::Filter filtering{};

    DrawImage build(const Device& device);

    static Image get_image_only(const Device& device, uint32_t width,
                                uint32_t height);
};

} // namespace effect::api::vulkan

#endif
