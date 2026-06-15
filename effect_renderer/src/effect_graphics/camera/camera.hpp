#ifndef EFFECT_RENDERER_CAMERA_HPP
#define EFFECT_RENDERER_CAMERA_HPP

#include "glm/ext/matrix_float4x4.hpp"
namespace effect::renderer {

struct Camera2DDesc {};

struct Camera2D {
    glm::mat4 view{};
    static Camera2D build(const Camera2DDesc& desc);
};
} // namespace effect::renderer

#endif
