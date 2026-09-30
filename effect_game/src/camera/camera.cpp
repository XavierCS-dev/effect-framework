#include "effect_common/debug/logger.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/geometric.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/trigonometric.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <memory>
#include <print>
#include <span>
#include <vector>

#include "effect_game/camera/camera.hpp"

using namespace effect::game;

Camera3D Camera3D::build([[maybe_unused]] const Camera3DDesc& desc) {

    return {CameraMatrices{
                .projection = build_projection(desc.width, desc.height,
                                               desc.fovy, desc.projection_type),

                .view = glm::identity<glm::mat4>()},
            desc.width,
            desc.height,
            desc.fovy,
            desc.projection_type,
            desc.move_speed,
            desc.look_speed};
}

glm::mat4 Camera3D::build_projection(float width, float height, float fovy,
                                     ProjectionType projection_type) {
    glm::mat4 projection{glm::identity<glm::mat4>()};

    float f = 0.0;
    float aspect_ratio = 0.0;

    switch (projection_type) {
    case effect::game::ProjectionType::ePerspective:
        f = 1.0 / std::tan(fovy / 2.0);
        aspect_ratio = width / height;
        projection = {{f / aspect_ratio, 0.0, 0.0, 0.0},
                      {0.0, f, 0.0, 0.0},
                      {0.0, 0.0, 0.0, 1.0},
                      {0.0, 0.0, m_near, 0.0}};
        return projection;
        break;
    default:
        effect::log_err("Invalid projection type",
                        std::source_location::current(), true);
        break;
    }
    return projection;
}

void Camera3D::update_projection() {
    m_matrices.projection =
        build_projection(m_width, m_height, m_fovy, m_projection_type);
}

glm::mat4 Camera3D::build_view(glm::vec3 position, glm::vec3 front,
                               glm::vec3 up) {
    return glm::lookAt(position, position + front, up);
}

void Camera3D::update_view() {
    m_matrices.view = build_view(m_position, m_front, m_up);
}

void Camera3D::set_dimensions(float width, float height) {
    m_width = width;
    m_height = height;
}
void Camera3D::set_fov(float fovy) { m_fovy = fovy; }

void Camera3D::set_translation(glm::vec3 position) { m_position = position; }

void Camera3D::set_position(glm::vec3 position) { m_position = position; }

void Camera3D::translate(glm::vec3 velocity) {
    m_position += velocity.z * m_move_speed * m_front;
    m_position -=
        velocity.x * m_move_speed * glm::normalize(glm::cross(m_front, m_up));
    // WARNING Has the very specific behaviour of moving up or down fixed along
    // the y axis. This may or may not need to be more generic for a true fly
    // cam
    m_position.y += velocity.y * m_move_speed;
}

void Camera3D::set_move_speed(float move_speed) { m_move_speed = move_speed; }

void Camera3D::set_look_speed(float look_speed) { m_look_speed = look_speed; }

void Camera3D::set_rotation(float yaw, float pitch) {
    m_yaw = yaw;
    m_pitch = pitch;
}

void Camera3D::rotate(float x_movement, float y_movement) {
    m_yaw -= x_movement * m_look_speed;
    m_pitch -= y_movement * m_look_speed;
    if (m_pitch > 89.0) {
        m_pitch = 89.0;
    } else if (m_pitch < -89.0) {
        m_pitch = -89.0;
    }
    m_front.x = std::cos(glm::radians(m_yaw)) * std::cos(glm::radians(m_pitch));
    m_front.y = std::sin(glm::radians(m_pitch));
    m_front.z = std::sin(glm::radians(m_yaw)) * std::cos(glm::radians(m_pitch));
    m_front = glm::normalize(m_front);
}

std::span<const std::byte> Camera3D::data_ref() const {
    const std::byte* ptr = reinterpret_cast<const std::byte*>(&m_matrices);
    return std::span<const std::byte>(ptr, sizeof(m_matrices));
}

std::array<std::byte, sizeof(CameraMatrices)> Camera3D::data() const {
    std::array<std::byte, sizeof(CameraMatrices)> camera_data;
    std::memcpy(camera_data.data(), &m_matrices, sizeof(CameraMatrices));
    return camera_data;
}
