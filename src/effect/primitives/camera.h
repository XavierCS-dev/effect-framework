#ifndef EFFECT_EFFECT_CAMERA_H
#define EFFECT_EFFECT_CAMERA_H

#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
namespace effect {
struct Camera {
    glm::mat4 projection{};
    glm::mat4 view{};
};
} // namespace effect

#endif
