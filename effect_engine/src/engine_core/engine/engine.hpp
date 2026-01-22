#ifndef EFFECT_ENGINE_ENGINE_HPP
#define EFFECT_ENGINE_ENGINE_HPP

#include "SDL3/SDL_video.h"
#include "effect_engine/engine/engine_handle.h"
#include "effect_engine/game/game_api.h"
#include "effect_engine/primitives/extent.h"
#include "effect_renderer/debug/debug_ui.hpp"
#include "effect_renderer/primitives/render_node.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_renderer/renderer/renderer.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include "effect_renderer/util/util_macros.hpp"
#include "engine_core/camera/camera.hpp"
#include "engine_core/inputs/input_registry.hpp"

namespace effect::engine {

class Engine {
  public:
    GETTER(running)
    GETTER(initialised)

    Engine(renderer::Renderer renderer, SDL_Window* window,
           EfeExtent2D desired_extent, InputRegistry registry,
           std::optional<renderer::DebugUI> debug_ui)
        : m_renderer(std::move(renderer)), m_window(window),
          m_desired_extent{desired_extent}, m_input_registry{registry},
          m_debug_ui{std::move(debug_ui)} {}

    // input registry refresh can go in here
    void begin_frame(uint64_t frame_num);
    void resize(uint32_t width, uint32_t height);
    // For both debug ui andn input registry.
    void process_event(const SDL_Event& event);
    void process_inputs(uint64_t frame_number, double delta_time);
    // draw regeneration and ECS
    void update();
    // self explanatory
    void draw();

    void init();

    void set_camera_speed(float speed);
    void toggle_menu_mode();

    void idle();
    void destroy();

  private:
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
    bool m_menu_mode{false};
    bool m_running{true};
    renderer::UniformData m_uniform_data{};
    renderer::DebugInfo m_debug_info{};
};
} // namespace effect::engine

#endif
