#ifndef EFFECT_VULKAN_RENDERER_BUILDER_IMPL_H
#define EFFECT_VULKAN_RENDERER_BUILDER_IMPL_H

#include <effect_renderer/renderer/renderer_builder.hpp>
#include <effect_renderer/util/util_macros.hpp>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

namespace effect::renderer {
class RendererBuilder::Impl {
  public:
    SETTER(vk::SurfaceKHR, surface, surface)
    SETTER(vk::PresentModeKHR, present_mode, present_mode)
    SETTER(vk::Extent2D, window_dimensions, window_dimensions)

    vk::Extent2D window_dimensions{};
    vk::PresentModeKHR present_mode{};
    vk::SurfaceKHR surface{};

    effect::renderer::Renderer::Impl
    build(std::unique_ptr<renderer::Instance::Impl> instance);

  private:
};

} // namespace effect::renderer

#endif
