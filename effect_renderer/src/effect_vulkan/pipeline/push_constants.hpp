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

// Make sure this is aligned properly
struct VertexPushConstants {
    vk::DeviceAddress uv_buffer;
    vk::DeviceAddress entity_buffer;
    vk::DeviceAddress uniform_buffer;
};

struct FragmentPushConstants {
    uint32_t texture_index;
    uint32_t sampler_index;
};

struct SpriteVertexPushConstants {
    vk::DeviceAddress uv_buffer;
    vk::DeviceAddress entity_buffer;
    vk::DeviceAddress uniform_buffer;
    glm::vec2 sprite_dims;
    uint64_t uv_index;
};

struct SpriteFragmentPushConstants {
    uint32_t sprite_index;
    uint32_t sampler_index{0};
};

} // namespace effect::renderer::vulkan

#endif
