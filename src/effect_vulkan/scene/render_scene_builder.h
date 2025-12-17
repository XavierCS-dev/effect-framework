#ifndef EFFECT_VULKAN_RENDER_SCENE_BUILDER_H
#define EFFECT_VULKAN_RENDER_SCENE_BUILDER_H

#include "effect/gltf/gltf_loader.h"
#include "effect_vulkan/scene/render_scene.h"
namespace effect::api::vulkan {
class RenderSceneBuilder {
  public:
    static RenderScene from_gltf(GLTFLoader loader);

    RenderScene build(const Device& device);

  private:
};
} // namespace effect::api::vulkan

#endif
