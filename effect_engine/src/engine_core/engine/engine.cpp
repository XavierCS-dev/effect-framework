#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_keycode.h"
#include "SDL3/SDL_scancode.h"
#include "SDL3/SDL_timer.h"
#include "SDL3/SDL_vulkan.h"
#include "effect_engine/input/camera_maths.h"
#include "effect_renderer/primitives/camera.hpp"
#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_vulkan/constants.h"
#include "engine_core/camera/camera.hpp"
#include "engine_core/engine/engine.hpp"
#include "engine_core/engine/engine_handler.hpp"
#include "engine_util/model_loader.hpp"
#include "glm/detail/qualifier.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include <SDL3/SDL_keycode.h>
#include <expected>

using namespace effect::engine;

void Engine::init() {
    m_scene_data.emplace(m_renderer.allocate_scene_data(
        m_desired_extent.width, m_desired_extent.height));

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
    m_render_nodes.push_back(
        load_model(m_renderer, *m_scene_data, "./cube.glb", 0));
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
    auto& scene_data = *m_scene_data;
    scene_data.update_instances(
        m_renderer.device(), m_renderer.queue(), m_renderer.data_writer(),
        m_render_nodes[0].instance_block, instance_dat, 0);
    m_initialised = true;
}

void Engine::begin_frame(uint64_t frame_number) {
    m_renderer.begin_frame(frame_number, *m_scene_data);
    m_input_registry.refresh();
}

void Engine::set_camera_speed(float speed) { m_camera.base_speed = speed; }

void Engine::resize(uint32_t width, uint32_t height) {
    m_desired_extent.width = width;
    m_desired_extent.height = height;
    m_renderer.resize(*m_scene_data, width, height);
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

void Engine::process_inputs(uint64_t frame_number, double delta_time) {
    auto accumulated_time = 0.0;
    if (m_debug_ui) {
        m_debug_info.node_count = m_render_nodes.size();
        m_debug_info.world_position = m_camera.eye;
        if (accumulated_time > 1.0) {
            m_debug_info.fps = 1.0 / delta_time;
            accumulated_time = 0.0;
        }
        m_debug_info.instance_count = 0;
        for (auto& node : m_render_nodes) {
            auto block = m_scene_data->instances().get(node.instance_block);
            m_debug_info.instance_count += block->get().count;
        }
        m_debug_info.instance_buffer_bytes =
            m_scene_data->instance_buffer_allocator().end_bytes();
        m_debug_info.instance_buffer_end =
            m_scene_data->instance_buffer_allocator().end();
        m_debug_info.instance_buffer_size = m_scene_data->instance_buffer_size(
            frame_number % api::vulkan::FRAMES_IN_FLIGHT);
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
    m_scene_data->update_uniforms(m_renderer.device(), m_renderer.queue(),
                                  m_renderer.data_writer(), m_uniform_data,
                                  frame_number % api::vulkan::FRAMES_IN_FLIGHT);
}

void Engine::update() {
    m_renderer.regenerate_draws(m_render_nodes, *m_scene_data);
}

void Engine::draw() { m_renderer.draw(m_render_nodes, *m_scene_data); }

void Engine::idle() { m_renderer.idle(); };

void Engine::destroy() {
    m_renderer.destroy_scene_data(std::move(*m_scene_data));
    if (m_debug_ui) {
        m_renderer.destroy_debug_ui(*m_debug_ui);
    }
    auto [ninstance, nsurface] = m_renderer.destroy();
    SDL_Vulkan_DestroySurface(ninstance.instance(), nsurface, nullptr);
    ninstance.destroy();
    SDL_DestroyWindow(m_window);
    SDL_Quit();
}
