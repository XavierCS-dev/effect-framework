#ifndef EFFECT_VULKAN_SCENE_DATA_BUILDER_H
#define EFFECT_VULKAN_SCENE_DATA_BUILDER_H

#include "effect_renderer/util/util_macros.hpp"
#include "effect_vulkan/device/device.h"
#include <effect_renderer/scene_data/scene_data.hpp>
#include <effect_vulkan/rendering/mesh.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {
class SceneDataBuilder {
  public:
    SETTER(vk::Extent2D, target_extent, extent)
    SETTER(vk::Format, target_format, format)

    renderer::SceneData build(const Device& device);

    vk::Extent2D target_extent{};
    vk::Format target_format{};

  private:
};
} // namespace effect::api::vulkan

#endif
