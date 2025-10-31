#ifndef EFFECT_VULKAN_PUSH_CONSTANTS_H
#define EFFECT_VULKAN_PUSH_CONSTANTS_H

#include <vulkan/vulkan.hpp>
namespace effect::api::vulkan {

// Make sure this is aligned properly
struct PushConstants {
    vk::DeviceAddress vertex_buffer;
};
} // namespace effect::api::vulkan

#endif
