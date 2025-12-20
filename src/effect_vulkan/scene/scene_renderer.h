#ifndef EFFECT_VULKAN_SCENE_RENDERER_H
#define EFFECT_VULKAN_SCENE_RENDERER_H

#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/rendering/render_context.h"
#include "effect_vulkan/scene/scene_data.h"
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {

// Will have its own queue later, therefore command buffer etc
// Will need to wait on the transfer queue though`
class SceneRenderer {
  public:
    void Draw(SceneData& data, RenderContext& ctx, vk::CommandBuffer cmd,
              Queue& queue);

  private:
};

} // namespace effect::api::vulkan

#endif
