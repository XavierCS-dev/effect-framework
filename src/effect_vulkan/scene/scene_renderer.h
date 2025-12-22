#ifndef EFFECT_VULKAN_SCENE_RENDERER_H
#define EFFECT_VULKAN_SCENE_RENDERER_H

#include "effect_vulkan/pipeline/push_constants.h"
#include "effect_vulkan/rendering/render_context.h"
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {

// Will have its own queue later, therefore command buffer etc
// Will need to wait on the transfer queue though`
class SceneRenderer {
  public:
    void draw(const RenderContext& ctx, vk::CommandBuffer cmd,
              VertexPushConstants* vpush,
              std::array<FragmentPushConstants*, 3> fpush);

  private:
};

} // namespace effect::api::vulkan

#endif
