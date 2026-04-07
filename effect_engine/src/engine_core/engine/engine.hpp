#ifndef EFFECT_ENGINE_ENGINE_HPP
#define EFFECT_ENGINE_ENGINE_HPP

#include "SDL3/SDL_video.h"
#include "effect_common/common.h"
#include "effect_common/debug/debug_ui.hpp"
#include "effect_common/util/util_macros.hpp"
#include "effect_engine/ecs/ecs.h"
#include "effect_engine/game/game_api.h"
#include "effect_engine/primitives/extent.h"
#include "effect_renderer/common.h"
#include "effect_renderer/primitives/draw_cmd.hpp"
#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/render_node.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_renderer/renderer/renderer.hpp"
#include "engine_core/camera/camera.hpp"
#include "engine_core/inputs/input_registry.hpp"
#include "engine_ecs/world.hpp"
#include "engine_util/assets/asset_loader.hpp"
#include <filesystem>
#include <unordered_map>
#include <vector>

namespace effect::engine {

struct EngineDesc {
    std::string app_name;
    EfeExtent2D desired_extent{};
    bool debug_ui;
    EfePresentMode present_mode;
};

class Engine {
  public:
    GETTER(running)
    GETTER(initialised)
    GETTER_REF_MUT(ecs_world)

    Engine(renderer::Renderer renderer, SDL_Window* window,
           EfeExtent2D desired_extent, InputRegistry registry,
           std::optional<renderer::DebugUI> debug_ui, EfeEcsWorld ecs_world)
        : m_renderer(std::move(renderer)), m_window(window),
          m_desired_extent{desired_extent}, m_input_registry{registry},
          m_debug_ui{std::move(debug_ui)}, m_ecs_world{std::move(ecs_world)} {}

    static Engine build(const EngineDesc& desc);

    // input registry refresh can go in here
    void begin_frame(uint64_t frame_num);
    void resize(uint32_t width, uint32_t height);
    // For both debug ui andn input registry.
    void process_event(const SDL_Event& event);
    void process_inputs(double delta_time);
    // draw regeneration and ECS
    void update(double delta_time);
    // self explanatory
    void draw();

    void init();

    void set_camera_speed(float speed);
    void toggle_menu_mode();
    void load_gltf(std::filesystem::path& path, EfeModelAssetID id);
    void unload_gltf(EfeModelAssetID id);
    void load_mesh(std::string mesh_name, EfeModelAssetID asset_id,
                   EfeMeshID mesh_id);

    void idle();
    void destroy();

  private:
    effect::renderer::Renderer m_renderer;
    SDL_Window* m_window;
    EfeExtent2D m_desired_extent;
    InputRegistry m_input_registry;
    std::optional<renderer::DebugUI> m_debug_ui;
    EfeEcsWorld m_ecs_world{};
    EfeApiGameConfig m_game_config{};
    std::vector<renderer::RenderInstanceData> m_instance_data{};
    std::vector<renderer::DrawCmd> m_draws{};
    std::unordered_map<EfeMeshID, std::vector<renderer::RenderInstanceData>>
        m_mesh_buckets{};
    Camera m_camera;
    CameraController m_camera_controller;
    AssetLoader m_asset_loader{};
    bool m_initialised{false};
    bool m_menu_mode{false};
    bool m_running{true};
    double m_accumulated_time{0.0};
    renderer::UniformData m_uniform_data{};
    renderer::DebugInfo m_debug_info{};
};
} // namespace effect::engine

#endif
