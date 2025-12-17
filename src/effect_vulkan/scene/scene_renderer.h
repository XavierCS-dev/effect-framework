#ifndef EFFECT_VULKAN_SCENE_RENDERER_H
#define EFFECT_VULKAN_SCENE_RENDERER_H

#include "effect_vulkan/renderer/material.h"
#include "effect_vulkan/scene/scene.h"
#include "effect_vulkan/scene/scene_node.h"
#include <span>
namespace effect::api::vulkan {
class SceneRenderer {
  public:
    void DrawScene(const Scene& scene);

  private:
};

} // namespace effect::api::vulkan

#endif
