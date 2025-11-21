#ifndef EFFECT_UNIFORM_DATA_H
#define EFFECT_UNIFORM_DATA_H

#include "glm/ext/matrix_float4x4.hpp"
namespace effect {

struct UniformData {
    glm::mat4 projection_matrix;
};

} // namespace effect

#endif
