#ifndef EFFECT_PUSH_CONSTANTS_H
#define EFFECT_PUSH_CONSTANTS_H

#include <glm/mat4x4.hpp>
#include <vulkan/vulkan.hpp>

namespace effect {

struct PushConstants {
    glm::mat4 projection_matrix;
    vk::DeviceAddress vertex_buffer_address;
};

} // namespace effect
#endif
