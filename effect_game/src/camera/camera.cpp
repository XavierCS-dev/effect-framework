#include "effect_common/debug/logger.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/trigonometric.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstring>
#include <memory>
#include <span>
#include <vector>

#include "effect_game/camera/camera.hpp"

using namespace effect::game;

Camera3D Camera3D::build([[maybe_unused]] const Camera3DDesc& desc) {

    return {CameraMatrices{.projection = build_projection(
                               desc.width, desc.height, desc.fovy, desc.near,
                               desc.far, desc.projection_type),

                           .view = glm::identity<glm::mat4>()},
            desc.width,
            desc.height,
            desc.fovy,
            desc.near,
            desc.far,
            desc.projection_type};
}

glm::mat4 Camera3D::build_projection(float width, float height, float fovy,
                                     float near, float far,
                                     ProjectionType projection_type) {
    glm::mat4 projection{glm::identity<glm::mat4>()};

    switch (projection_type) {
    case effect::game::ProjectionType::ePerspective:
        projection = glm::perspectiveFov(fovy, width, height, near, far);
        break;
    default:
        effect::log_err("Invalid projection type",
                        std::source_location::current(), true);
        break;
    }
    return projection;
}

void Camera3D::update_projection() {
    // Swapped near and far for reverse depth
    m_matrices.projection = build_projection(m_width, m_height, m_fovy, m_far,
                                             m_near, m_projection_type);
}

void Camera3D::set_dimensions(float width, float height) {
    m_width = width;
    m_height = height;
}
void Camera3D::set_fov(float fovy) { m_fovy = fovy; }

std::span<const std::byte> Camera3D::data_ref() const {
    const std::byte* ptr = reinterpret_cast<const std::byte*>(&m_matrices);
    return std::span<const std::byte>(ptr, sizeof(m_matrices));
}

std::array<std::byte, sizeof(CameraMatrices)> Camera3D::data() const {
    std::array<std::byte, sizeof(CameraMatrices)> camera_data;
    std::memcpy(camera_data.data(), &m_matrices, sizeof(CameraMatrices));
    return camera_data;
}
