#ifndef EFFECT_ENGINE_ENGINE_HPP
#define EFFECT_ENGINE_ENGINE_HPP

#include "SDL3/SDL_video.h"
#include "effect_engine/primitives/extent.h"
#include "effect_renderer/primitives/render_node.hpp"
#include "effect_renderer/renderer/renderer.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include "engine_core/camera/camera.hpp"
#include "engine_core/inputs/input_registry.hpp"
#include <expected>

namespace effect::engine {
class Engine {
  public:
    Engine(renderer::Renderer renderer, SDL_Window* window,
           EfeExtent2D desired_extent, InputRegistry registry)
        : m_renderer(std::move(renderer)), m_window(window),
          m_desired_extent{desired_extent}, m_input_registry{registry} {}

    void init();
    std::expected<int, std::string> run();

  private:
    effect::renderer::Renderer m_renderer;
    SDL_Window* m_window;
    EfeExtent2D m_desired_extent;
    InputRegistry m_input_registry;
    Camera m_camera;
    CameraController m_camera_controller;
    std::optional<effect::renderer::SceneData> m_scene_data{};
    std::vector<renderer::RenderNode> m_render_nodes{};
    bool m_initialised{false};
    uint64_t m_frame{0};
};
} // namespace effect::engine

#endif
