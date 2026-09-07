#ifndef EFFECT_RENDERER_CAMERA_HPP
#define EFFECT_RENDERER_CAMERA_HPP

#include "glm/ext/matrix_float4x4.hpp"
#include <cstddef>
#include <span>
#include <vector>
namespace effect::game {

struct Camera3DDesc {};

struct CameraMatrices {
    glm::mat4 projection{};
    glm::mat4 view{};
};

struct Camera3D {
    CameraMatrices matricies{};
    static Camera3D build(const Camera3DDesc& desc);

    static consteval size_t data_size() { return sizeof(CameraMatrices); }
    std::span<const std::byte> data_ref() const;
    std::array<std::byte, sizeof(CameraMatrices)> data() const;
};
} // namespace effect::game

#endif
