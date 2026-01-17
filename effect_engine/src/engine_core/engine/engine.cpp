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

void Engine::set_camera_speed(float speed) { m_camera.base_speed = speed; }
