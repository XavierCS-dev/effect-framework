#ifndef EFFECT_EFFECT_RENDER_INSTANCE_DATA_H
#define EFFECT_EFFECT_RENDER_INSTANCE_DATA_H

#include "glm/ext/matrix_float4x4.hpp"
namespace effect {
struct RenderInstanceData {
    glm::mat4 transformation;
};
} // namespace effect

#endif
