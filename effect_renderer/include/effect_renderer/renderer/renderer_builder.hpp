#ifndef EFFECT_RENDERER_RENDERER_BUILDER_HPP
#define EFFECT_RENDERER_RENDERER_BUILDER_HPP

#include "effect_renderer/common.hpp"
#include "effect_renderer/renderer/renderer.hpp"
#include "effect_renderer/util/util_macros.hpp"
#include "vulkan/vulkan.hpp"
#include <memory>

namespace effect::renderer {

class RendererBuilder {
  public:
    RendererBuilder() {};
    SETTER(vk::SurfaceKHR, surface, surface)
    SETTER(PresentMode, present_mode, present_mode)
    SETTER(uint32_t, window_width, window_width)
    SETTER(uint32_t, window_height, window_height)

    uint32_t window_width;
    uint32_t window_height;
    // Unavoidable for now
    vk::SurfaceKHR surface{};
    PresentMode present_mode{};

    Renderer build(Instance&& instance);
};

} // namespace effect::renderer

#endif
