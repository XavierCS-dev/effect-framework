#ifndef EFFECT_VULKAN_PUSH_CONSTANTS_HPP
#define EFFECT_VULKAN_PUSH_CONSTANTS_HPP

#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float2.hpp"
#include <cstdint>
#include <vulkan/vulkan.hpp>
namespace effect::renderer::vulkan {

struct PushConstants {
    struct Pixel2D {
        struct Vertex {
            vk::DeviceAddress entity_data;
            vk::DeviceAddress scene_data;
            glm::vec2 sprite_dims;
        };
        struct Fragment {
            uint32_t texture_idx;
        };
    };
    struct Standard2D {
        struct Vertex {
            vk::DeviceAddress entity_data;
            vk::DeviceAddress scene_data;
            vk::DeviceAddress uv_data;
        };
        struct Fragment {
            uint32_t texture_index;
        };
    };

    struct PostProcessing {
        uint32_t draw_image_index;
    };
};
} // namespace effect::renderer::vulkan

#endif
