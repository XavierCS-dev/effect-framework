#ifndef EFFECT_RENDERER_CAMERA_HPP
#define EFFECT_RENDERER_CAMERA_HPP

#include "glm/ext/matrix_float4x4.hpp"
#include <cstddef>
#include <span>
#include <vector>
namespace effect::game {

enum class ProjectionType {
    ePerspective,
};

struct Camera3DDesc {
    float width{};
    float height{};
    float fovy{};
    float near{};
    float far{};
    ProjectionType projection_type{};
};

struct CameraMatrices {
    glm::mat4 projection{};
    glm::mat4 view{};
};

struct Camera3D {
    CameraMatrices matrices{};
    float near{};
    float far{};
    ProjectionType projection_type{};
    static Camera3D build(const Camera3DDesc& desc);

    static glm::mat4 build_projection(float width, float height, float fovy,
                                      float near, float far,
                                      ProjectionType projection_type);
    void update_projection(float width, float height, float fovy);
    static consteval size_t data_size() { return sizeof(CameraMatrices); }
    std::span<const std::byte> data_ref() const;
    std::array<std::byte, sizeof(CameraMatrices)> data() const;
};
} // namespace effect::game

#endif
