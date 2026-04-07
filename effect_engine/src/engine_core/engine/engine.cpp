#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_keycode.h"
#include "SDL3/SDL_scancode.h"
#include "SDL3/SDL_vulkan.h"
#include "effect_common/common.h"
#include "effect_engine/game/game_api.h"
#include "effect_renderer/common.h"
#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_vulkan/constants.h"
#include "engine_core/camera/camera.hpp"
#include "engine_core/engine/engine.hpp"
#include "engine_core/rendering/instance_batching.hpp"
#include "engine_util/model_loader.hpp"
#include "glm/detail/qualifier.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include <SDL3/SDL_keycode.h>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <print>
#include <unistd.h>
#include <vector>

using namespace effect::engine;

void Engine::init() {
    m_camera = Camera{};
    m_camera.base_speed = 30.0;
    m_camera.look_speed = 0.05;
    m_camera.eye = glm::vec3{0.0, 0.0, 10.0};
    m_camera.forward = glm::vec3{0.0, 0.0, 1.0};
    m_camera.up = glm::vec3{0.0, 1.0, 0.0};
    m_camera.projection = glm::perspective(
        glm::radians(60.0f),
        static_cast<float>(m_desired_extent.width) / m_desired_extent.height,
        10000.0f, 0.1f);
    m_camera.view = glm::lookAtLH(m_camera.eye, m_camera.eye + m_camera.forward,
                                  m_camera.up);
    m_camera.roll = 0.0;
    m_camera.yaw = -90.0;
    m_camera.pitch = 0.0;

    m_uniform_data = {m_camera.projection, m_camera.view};
    // TODO: temporary
    m_camera.eye = glm::vec3{0.0, 4.0, 10.0};

    m_camera_controller = CameraController{};
    m_camera_controller.update_move(FPSCamera3D::move);

    m_input_registry.bindings.cam_forward_bind = SDL_SCANCODE_W;
    m_input_registry.bindings.cam_backward_bind = SDL_SCANCODE_S;
    m_input_registry.bindings.cam_right_bind = SDL_SCANCODE_D;
    m_input_registry.bindings.cam_left_bind = SDL_SCANCODE_A;

    std::println("Game not initialised!");
    std::abort();
    //  m_ecs_world.world->init(m_ecs_world, game_api);

    m_initialised = true;
}

void Engine::begin_frame(uint64_t frame_number) {
    m_renderer.begin_frame(frame_number);
    m_input_registry.refresh();
    m_instance_data.clear();
    m_draws.clear();
    for (auto& bucket : m_mesh_buckets) {
        bucket.second.clear();
    }
}

void Engine::set_camera_speed(float speed) { m_camera.base_speed = speed; }

void Engine::resize(uint32_t width, uint32_t height) {
    m_desired_extent.width = width;
    m_desired_extent.height = height;
    m_renderer.resize(width, height);
}

void Engine::process_event(const SDL_Event& event) {
    switch (event.type) {
    case SDL_EVENT_QUIT:
        m_running = false;
        break;
    case SDL_EVENT_WINDOW_RESIZED:
        int width;
        int height;
        SDL_GetWindowSizeInPixels(m_window, &width, &height);
        resize(width, height);
        break;
    case SDL_EVENT_KEY_DOWN:
        if (event.key.key == SDLK_TAB) {
            toggle_menu_mode();
        }
        break;
    }
    m_input_registry.process_event(event);
    if (m_debug_ui) {
        m_debug_ui->process_event(event);
    }
}

void Engine::process_inputs(double delta_time) {
    if (m_debug_ui) {
        m_accumulated_time += delta_time;
        m_debug_info.node_count = 0;
        m_debug_info.world_position = m_camera.eye;
        if (m_accumulated_time > 0.5) {
            m_debug_info.fps = 1.0 / delta_time;
            m_accumulated_time = 0.0;
        }
        m_debug_info.instance_count = 0;
        m_renderer.export_buffer_data(m_debug_info);
        m_debug_ui->begin_render_frame(m_debug_info);
        m_renderer.set_debug_ui(*m_debug_ui);
    }
    if (m_menu_mode) {
        SDL_SetWindowRelativeMouseMode(m_window, false);
        SDL_ShowCursor();
    } else {
        SDL_SetWindowRelativeMouseMode(m_window, true);
        m_input_registry.process_keyboard_state();
        m_camera_controller.move(m_input_registry, m_camera, delta_time);
    }
    m_uniform_data.view_matrix = m_camera.view;
    m_renderer.update_uniforms(m_uniform_data);
}

void Engine::update([[maybe_unused]] double delta_time) {
    // This is catestrophic in any normal circumstance but right now we
    // pretend this instance data is a parameter

    // m_ecs_world.world->advance_systems(delta_time);
}

void Engine::draw() {
    /*
    create_entity_draws(*m_ecs_world.world, m_renderer, m_instance_data,
                        m_draws, m_mesh_buckets);
    m_renderer.update_instances(m_instance_data);
    m_renderer.draw(m_draws);
    */
}

void Engine::idle() { m_renderer.idle(); };

void Engine::destroy() {
    if (m_debug_ui) {
        m_renderer.destroy_debug_ui(*m_debug_ui);
    }
    auto [ninstance, nsurface] = m_renderer.destroy();
    SDL_Vulkan_DestroySurface(ninstance.instance(), nsurface, nullptr);
    ninstance.destroy();
    SDL_DestroyWindow(m_window);
    SDL_Quit();
}

void Engine::toggle_menu_mode() { m_menu_mode = !m_menu_mode; }

void Engine::load_gltf(std::filesystem::path& path, EfeModelAssetID id) {
    m_asset_loader.load_gltf(path, id);
}

void Engine::unload_gltf(EfeModelAssetID id) { m_asset_loader.unload_gltf(id); }

void Engine::load_mesh(std::string mesh_name, EfeModelAssetID asset_id,
                       EfeMeshID mesh_id) {
    effect::engine::load_mesh(m_renderer, m_asset_loader, asset_id, mesh_name,
                              mesh_id);
}
