#ifndef EFFECT_VULKAN_SCENE_RENDERER_HPP
#define EFFECT_VULKAN_SCENE_RENDERER_HPP

#include "effect_renderer/primitives/draw_cmd.hpp"
#include "effect_vulkan/rendering/render_context.hpp"
#include <vulkan/vulkan_handles.hpp>
namespace effect::renderer::vulkan {

// Will have its own queue later, therefore command buffer etc
// Will need to wait on the transfer queue though`
class SceneRenderer {
  public:
    SceneRenderer(const RenderContext& ctx, vk::CommandBuffer cmd)
        : m_ctx{ctx}, m_cmd{cmd} {}
    void begin();
    void draw(std::span<const renderer::DrawCmd> draws);
    void end();

  private:
    const RenderContext& m_ctx;
    vk::CommandBuffer m_cmd;
};

} // namespace effect::renderer::vulkan

#endif
