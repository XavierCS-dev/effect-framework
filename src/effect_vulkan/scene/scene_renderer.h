#ifndef EFFECT_VULKAN_SCENE_RENDERER_H
#define EFFECT_VULKAN_SCENE_RENDERER_H

#include "effect_vulkan/pipeline/push_constants.h"
#include "effect_vulkan/rendering/draw_cmd.h"
#include "effect_vulkan/rendering/render_context.h"
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {

// Will have its own queue later, therefore command buffer etc
// Will need to wait on the transfer queue though`
class SceneRenderer {
  public:
    SceneRenderer(const RenderContext& ctx, vk::CommandBuffer cmd)
        : m_ctx{ctx}, m_cmd{cmd} {}
    void begin();
    void draw(std::span<DrawCmd> draws);
    void end();

  private:
    const RenderContext& m_ctx;
    vk::CommandBuffer m_cmd;
};

} // namespace effect::api::vulkan

#endif
