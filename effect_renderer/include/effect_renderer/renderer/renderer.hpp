#ifndef EFFECT_RENDERER_RENDERER_HPP
#define EFFECT_RENDERER_RENDERER_HPP

#include "effect_renderer/renderer/graphics_handles.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include <effect_renderer/common.hpp>
#include <effect_renderer/primitives/camera.hpp>
#include <effect_renderer/primitives/model_data.hpp>
#include <effect_renderer/primitives/render_instance_data.hpp>
#include <effect_renderer/primitives/render_node.hpp>
#include <effect_renderer/renderer/instance.hpp>
#include <effect_renderer/util/util_macros.hpp>
#include <span>

namespace effect::renderer {

class RendererBuilder;

class Renderer {
  public:
    void begin_frame(uint64_t frame_index, SceneData& scene_data);
    void draw(std::span<RenderNode> nodes, SceneData& scene_data);
    // TODO: Make frame dependent:

    void regenerate_draws(std::span<RenderNode> nodes, SceneData& scene_data);
    GraphicsHandles& temporary_handles();
    SceneData allocate_scene_data(uint32_t target_width,
                                  uint32_t target_height);
    void destroy_scene_data(SceneData data);

    void idle();

    void resize(uint32_t width, uint32_t height);

    [[nodiscard]]
    std::pair<Instance, vk::SurfaceKHR> destroy();

    Renderer(Renderer&&);
    Renderer(const Renderer&) = delete;
    Renderer& operator=(Renderer&&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    ~Renderer();

  private:
    class Impl;
    Renderer(std::unique_ptr<Renderer::Impl> impl);
    friend RendererBuilder;
    std::unique_ptr<Impl> m_impl;
};
} // namespace effect::renderer

#endif
