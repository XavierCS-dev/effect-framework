#ifndef EFFECT_VULKAN_PUSH_CONSTANTS_HPP
#define EFFECT_VULKAN_PUSH_CONSTANTS_HPP

#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float2.hpp"
#include <vulkan/vulkan.hpp>
namespace effect::renderer::vulkan {

struct PushConstrants {
    struct Pixel2D {
        struct Vertex {
            vk::DeviceAddress entity_data;
            vk::DeviceAddress pixel_scene_data;
            glm::vec2 sprite_dims;
        };
        struct Fragment {
            uint32_t texture_idx;
            uint32_t sampler_idx;
        };
    };
};
} // namespace effect::renderer::vulkan

#endif
