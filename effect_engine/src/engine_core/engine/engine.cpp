#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_keycode.h"
#include "SDL3/SDL_scancode.h"
#include "SDL3/SDL_vulkan.h"
#include "effect_renderer/common.h"
#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_vulkan/constants.h"
#include "engine_core/camera/camera.hpp"
#include "engine_core/engine/engine.hpp"
#include "engine_util/model_loader.hpp"
#include "glm/detail/qualifier.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include <SDL3/SDL_keycode.h>
#include <print>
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

    m_uniform_data = {m_camera.projection, m_camera.view, glm::mat4{},
                      glm::mat4{}};
    // TODO: temporary
    m_camera.eye = glm::vec3{0.0, 202.0, 10.0};

    m_camera_controller = CameraController{};
    m_camera_controller.update_move(FPSCamera3D::move);

    m_input_registry.bindings.cam_forward_bind = SDL_SCANCODE_W;
    m_input_registry.bindings.cam_backward_bind = SDL_SCANCODE_S;
    m_input_registry.bindings.cam_right_bind = SDL_SCANCODE_D;
    m_input_registry.bindings.cam_left_bind = SDL_SCANCODE_A;

    // temporary model to test inputs.
    m_render_nodes.push_back(load_model(m_renderer, "./cube.glb"));
    std::vector<renderer::RenderInstanceData> instance_dat;

    for (auto i = 0; i < 200; i += 2) {
        for (auto j = 0; j < 200; j += 2) {
            for (auto k = 0; k < 200; k += 2) {
                renderer::RenderInstanceData data{};
                data.transformation =
                    glm::translate(glm::identity<glm::mat4>(), {i, j, k});
                instance_dat.push_back(data);
            }
        }
    }
    m_renderer.update_instances(m_render_nodes[0].instance_block, instance_dat);
    m_initialised = true;
}

void Engine::begin_frame(uint64_t frame_number) {
    m_renderer.begin_frame(frame_number);
    m_input_registry.refresh();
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

void Engine::toggle_menu_mode() { m_menu_mode = !m_menu_mode; }

void Engine::process_inputs(double delta_time) {
    if (m_debug_ui) {
        m_accumulated_time += delta_time;
        m_debug_info.node_count = m_render_nodes.size();
        m_debug_info.world_position = m_camera.eye;
        if (m_accumulated_time > 0.5) {
            m_debug_info.fps = 1.0 / delta_time;
            m_accumulated_time = 0.0;
        }
        m_debug_info.instance_count = 0;
        m_renderer.export_buffer_data(m_render_nodes, m_debug_info);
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

void Engine::update() {
    /* auto instance_data = renderer::RenderInstanceData{
        .transformation = glm::identity<glm::mat4>()};
    std::array<renderer::RenderInstanceData, 1> data = {instance_data};
    std::array<renderer::RenderInstanceData, 2> new_data = {instance_data,
                                                            instance_data};
    static std::vector<EfeRenderInstanceBlockID> ids{};
    static bool not_cycled = true;
    if (ids.size() > 1000 && not_cycled) {
        std::println("Greater than 1000");
        for (auto id : ids) {
            m_renderer.update_instances(id, new_data);
        }
        not_cycled = false;
    }
    if (ids.size() > 2000) {
        std::println("Greater than 2000");
        for (auto id : ids) {
            m_renderer.remove_instances(id);
        }
        not_cycled = true;
        ids.clear();
    }

    ids.push_back(m_renderer.insert_intances(data, {0, 0})); */
    m_renderer.regenerate_draws(m_render_nodes);
}

void Engine::draw() { m_renderer.draw(m_render_nodes); }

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
