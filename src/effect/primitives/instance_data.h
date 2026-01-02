#ifndef EFFECT_INSTANCE_DATA_H
#define EFFECT_INSTANCE_DATA_H

#include "glm/ext/matrix_float4x4.hpp"
namespace effect {
struct InstanceData {
    glm::mat4 transformation;
};
} // namespace effect

#endif
