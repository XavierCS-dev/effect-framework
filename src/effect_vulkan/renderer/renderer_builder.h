#ifndef EFFECT_VULKAN_RENDERER_BUILDER_H
#define EFFECT_VULKAN_RENDERER_BUILDER_H

#include "effect/descriptors/descriptors.h"
#include "effect/primitives/dimensions.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/device/instance.h"
#include "effect_vulkan/renderer/renderer.h"
#include <vulkan/vulkan_enums.hpp>
namespace effect::api::vulkan {
class RendererBuilder {
  public:
    SETTER(vk::SurfaceKHR, surface, surface)
    SETTER(vk::PresentModeKHR, present_mode, present_mode)
    SETTER(vk::Extent2D, window_dimensions, window_dimensions)

    vk::Extent2D window_dimensions{1280, 720};
    vk::PresentModeKHR present_mode{
        vk::PresentModeKHR::eFifo}; // guaranteed to be supported..I think
    vk::SurfaceKHR surface{};

    Renderer build(Instance&& instance);

  private:
};

} // namespace effect::api::vulkan

#endif
