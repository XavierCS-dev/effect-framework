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
    RendererBuilder();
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

    RendererBuilder& operator=(const RendererBuilder&) = delete;
    RendererBuilder& operator=(RendererBuilder&&);
    RendererBuilder(const RendererBuilder&) = delete;
    RendererBuilder(RendererBuilder&&);
    ~RendererBuilder();

  private:
    class Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace effect::renderer

#endif
