#ifndef EFFECT_PUSH_CONSTANTS_H
#define EFFECT_PUSH_CONSTANTS_H

#include "glm/ext/matrix_float4x4.hpp"
#include <vulkan/vulkan.hpp>
namespace effect {

struct GPUDrawPushConstants {
    glm::mat4 world_matrix;
    vk::DeviceAddress vertex_buffer;
};

} // namespace effect

#endif
