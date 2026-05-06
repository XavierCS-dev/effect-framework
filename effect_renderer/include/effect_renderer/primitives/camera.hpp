#ifndef EFFECT_RENDERER_CAMERA_HPP
#define EFFECT_RENDERER_CAMERA_HPP

#include "glm/ext/matrix_float4x4.hpp"
namespace effect::renderer {

enum class CameraType {
    ePerspective,
    eOrthographic,
};

struct CameraDesc {
    CameraType cam_type;
    uint32_t window_width;
    uint32_t window_height;
    float fovy;
};

struct Camera {
    glm::mat4 projection{};
    glm::mat4 view{};
    CameraType cam_type{};
    float fovy;

    void rebuild_projection(uint32_t window_width, uint32_t window_height);
    static Camera build(const CameraDesc& desc);
};
} // namespace effect::renderer

#endif
