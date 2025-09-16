#ifndef EFFECT_VULKAN_RENDERER_BUILDER_H
#define EFFECT_VULKAN_RENDERER_BUILDER_H

#include "effect/descriptors/descriptors.h"
#include "effect/primitives/dimensions.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/renderer/renderer.h"
namespace effect::api::vulkan {
// Debugging enabled by environmental variables, incl vulkan validation layers
struct RendererDescriptor {
    SETTER(std::string, app_name, app_name)
    SETTER(Extent2D, window_dimensions, window_dimensions)
    std::string app_name{"Effect Renderer"};
    Extent2D window_dimensions{1280, 720};
    PresentMode present_mode{PresentMode::Locked};
};

class RendererBuilder {
  public:
    SETTER(RendererDescriptor, desc, desc)

    RendererDescriptor desc{};

    Renderer build();

  private:
};

} // namespace effect::api::vulkan

#endif
