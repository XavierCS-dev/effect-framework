#ifndef EFFECT_CAMERA_BUILDER_H
#define EFFECT_CAMERA_BUILDER_H

#include "camera.h"
#include "util_macros.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class CameraBuilder {
  public:
    SETTER(vk::Extent2D, window_dimensions, dimensions)

    Camera build();

    vk::Extent2D window_dimensions{};

  private:
};

} // namespace effect
#endif
