#ifndef EFFECT_ENGINE_ENGINE_HPP
#define EFFECT_ENGINE_ENGINE_HPP

#include "SDL3/SDL_video.h"
#include "effect_engine/primitives/extent.h"
#include "effect_renderer/debug/debug_ui.hpp"
#include "effect_renderer/primitives/render_node.hpp"
#include "effect_renderer/renderer/renderer.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include "engine_core/camera/camera.hpp"
#include "engine_core/inputs/input_registry.hpp"

namespace effect::engine {

struct Engine {
    Engine(renderer::Renderer renderer, SDL_Window* window,
           EfeExtent2D desired_extent, InputRegistry registry,
           std::optional<renderer::DebugUI> debug_ui)
        : m_renderer(std::move(renderer)), m_window(window),
          m_desired_extent{desired_extent}, m_input_registry{registry},
          m_debug_ui{std::move(debug_ui)} {}

    void init();
    void set_camera_speed(float speed);
    effect::renderer::Renderer m_renderer;
    SDL_Window* m_window;
    EfeExtent2D m_desired_extent;
    InputRegistry m_input_registry;
    std::optional<renderer::DebugUI> m_debug_ui;
    Camera m_camera;
    CameraController m_camera_controller;
    std::optional<effect::renderer::SceneData> m_scene_data{};
    std::vector<renderer::RenderNode> m_render_nodes{};
    bool m_initialised{false};
    uint64_t m_frame{0};
};
} // namespace effect::engine

#endif
