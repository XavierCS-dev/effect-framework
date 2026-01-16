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
#include "engine_util/model_loader.hpp"
#include "glm/detail/qualifier.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/geometric.hpp"
#include "glm/gtc/quaternion.hpp"
#include "glm/gtc/type_ptr.hpp"
#include <SDL3/SDL_keycode.h>
#include <expected>
#include <print>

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

    m_camera_controller = CameraController{};
    m_camera_controller.update_move(FlyCamera3D::move);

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

std::expected<int, std::string> Engine::run() {
    if (!m_initialised) {
        return std::unexpected<std::string>("Engine was not initialised!");
    }
    // TODO: Temporary for FPS camera testing
    m_camera.eye = glm::vec3{0.0, 202.0, 10.0};

    auto running = true;

    auto& scene_data = *m_scene_data;

    renderer::UniformData data{m_camera.projection, m_camera.view, glm::mat4{},
                               glm::mat4{}};
    uint64_t frame{0};
    auto previous_time = SDL_GetTicksNS();
    auto current_time = SDL_GetTicksNS();
    double delta_time =
        static_cast<double>((SDL_GetTicksNS() - previous_time)) / 1000000000;
    while (running) {
        m_renderer.begin_frame(frame, scene_data);
        m_input_registry.refresh();
        SDL_Event event;
        current_time = SDL_GetTicksNS();
        delta_time =
            static_cast<double>(current_time - previous_time) / 1000000000;
        previous_time = current_time;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_EVENT_QUIT:
                running = false;
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                int width;
                int height;
                SDL_GetWindowSizeInPixels(m_window, &width, &height);
                m_desired_extent.width = width;
                m_desired_extent.height = height;
                m_renderer.resize(*m_scene_data, width, height);
                break;
            default:
                break;
            }
            m_input_registry.process_event(event);
        }
        m_input_registry.process_keyboard_state();
        m_camera_controller.move(m_input_registry, m_camera, delta_time);
        data.view_matrix = m_camera.view;
        scene_data.update_uniforms(m_renderer.device(), m_renderer.queue(),
                                   m_renderer.data_writer(), data,
                                   frame % api::vulkan::FRAMES_IN_FLIGHT);
        m_renderer.regenerate_draws(m_render_nodes, scene_data);
        m_renderer.draw(m_render_nodes, scene_data);
        ++frame;
    }
    m_renderer.idle();
    m_renderer.destroy_scene_data(std::move(scene_data));
    auto [ninstance, nsurface] = m_renderer.destroy();
    SDL_Vulkan_DestroySurface(ninstance.instance(), nsurface, nullptr);
    ninstance.destroy();
    SDL_DestroyWindow(m_window);
    SDL_Quit();

    return 0;
}
