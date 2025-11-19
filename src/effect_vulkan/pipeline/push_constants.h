#ifndef EFFECT_VULKAN_PUSH_CONSTANTS_H
#define EFFECT_VULKAN_PUSH_CONSTANTS_H

#include "glm/ext/matrix_float4x4.hpp"
#include <vulkan/vulkan.hpp>
namespace effect::api::vulkan {

// Make sure this is aligned properly
struct PushConstants {
    glm::mat4 projection;
    vk::DeviceAddress vertex_buffer;
    vk::DeviceAddress entity_buffer;
};
} // namespace effect::api::vulkan

#endif
