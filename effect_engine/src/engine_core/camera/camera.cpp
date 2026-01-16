#include "SDL3/SDL_events.h"
#include "engine_core/camera/camera.hpp"
#include "engine_core/inputs/input_registry.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/geometric.hpp"
#include "glm/trigonometric.hpp"
#include <cmath>
#include <limits>

using namespace effect::engine;

void CameraController::move(const InputRegistry& inputs, Camera& camera,
                            double time_delta) {
    m_move(inputs, camera, time_delta);
}

void FlyCamera3D::move(const InputRegistry& inputs, Camera& camera,
                       double time_delta) {
    camera.yaw -= inputs.mouse_state().xrel * camera.look_speed;
    camera.pitch -= inputs.mouse_state().yrel * camera.look_speed;
    if (camera.pitch >= 89.0) {
        camera.pitch = 89.0;
    } else if (camera.pitch <= -89.0) {
        camera.pitch = -89.0;
    }
    camera.forward.x = std::cos(glm::radians(camera.yaw)) *
                       std::cos(glm::radians(camera.pitch));
    camera.forward.y = std::sin(glm::radians(camera.pitch));
    camera.forward.z =
        std::sin(glm::radians(camera.yaw)) * cos(glm::radians(camera.pitch));
    camera.forward = glm::normalize(camera.forward);

    if (inputs.check_action(Action::eCameraForward)) {
        camera.eye +=
            camera.base_speed * static_cast<float>(time_delta) * camera.forward;
    }
    if (inputs.check_action(Action::eCameraBackward)) {
        camera.eye -=
            camera.base_speed * static_cast<float>(time_delta) * camera.forward;
    }
    if (inputs.check_action(Action::eCameraRight)) {
        camera.eye -= glm::normalize(glm::cross(camera.forward, camera.up)) *
                      static_cast<float>(time_delta) * camera.base_speed;
    }
    if (inputs.check_action(Action::eCameraLeft)) {
        camera.eye += glm::normalize(glm::cross(camera.forward, camera.up)) *
                      static_cast<float>(time_delta) * camera.base_speed;
    }
    camera.view =
        glm::lookAtLH(camera.eye, camera.eye + camera.forward, camera.up);
}

void CameraController::update_move(void (*func)(const InputRegistry&, Camera&,
                                                double)) {
    m_move = func;
}

void FPSCamera3D::move(const InputRegistry& inputs, Camera& camera,
                       double time_delta) {
    // Can probably optimise this
    camera.yaw -= inputs.mouse_state().xrel * camera.look_speed;
    camera.pitch -= inputs.mouse_state().yrel * camera.look_speed;
    if (camera.pitch >= 89.0) {
        camera.pitch = 89.0;
    } else if (camera.pitch <= -89.0) {
        camera.pitch = -89.0;
    }
    camera.forward.x = std::cos(glm::radians(camera.yaw)) *
                       std::cos(glm::radians(camera.pitch));
    camera.forward.y = std::sin(glm::radians(camera.pitch));
    camera.forward.z =
        std::sin(glm::radians(camera.yaw)) * cos(glm::radians(camera.pitch));
    camera.forward = glm::normalize(camera.forward);

    auto xz_forward = camera.forward;
    xz_forward.y = 0.0;
    auto right = glm::cross(camera.forward, camera.up);
    right.y = 0.0;

    glm::vec3 movement{};
    if (inputs.check_action(Action::eCameraForward)) {
        movement += xz_forward;
    }
    if (inputs.check_action(Action::eCameraBackward)) {
        movement -= xz_forward;
    }
    if (inputs.check_action(Action::eCameraRight)) {
        movement -= right;
    }
    if (inputs.check_action(Action::eCameraLeft)) {
        movement += right;
    }
    if (glm::length(movement) > 0) {
        camera.eye += glm::normalize(movement) *
                      static_cast<float>(time_delta) * camera.base_speed;
    }
    camera.view =
        glm::lookAtLH(camera.eye, camera.eye + camera.forward, camera.up);
}
