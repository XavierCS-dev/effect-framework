#ifndef EFFECT_RENDERER_CAMERA_HPP
#define EFFECT_RENDERER_CAMERA_HPP

#include "glm/ext/matrix_float4x4.hpp"
namespace effect::renderer {
struct Camera {
    glm::mat4 projection{};
    glm::mat4 view{};
};
} // namespace effect::renderer

#endif
