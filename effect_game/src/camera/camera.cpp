#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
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

    return {.matricies = {.projection = glm::identity<glm::mat4>(),

                          .view = glm::identity<glm::mat4>()}};
}

std::span<const std::byte> Camera3D::data_ref() const {
    const std::byte* ptr = reinterpret_cast<const std::byte*>(&matricies);
    return std::span<const std::byte>(ptr, sizeof(matricies));
}

std::array<std::byte, sizeof(CameraMatrices)> Camera3D::data() const {
    std::array<std::byte, sizeof(CameraMatrices)> camera_data;
    std::memcpy(camera_data.data(), &matricies, sizeof(CameraMatrices));
    return camera_data;
}
