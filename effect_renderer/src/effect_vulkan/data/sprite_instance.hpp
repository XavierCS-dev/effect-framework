#ifndef EFFECT_VULKAN_SPRITE_INSTANCE_HPP
#define EFFECT_VULKAN_SPRITE_INSTANCE_HPP

#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float2.hpp"
namespace effect::renderer::vulkan {

struct SpriteUV {
    glm::vec2 uv_tr;
    glm::vec2 uv_tl;
    glm::vec2 uv_bl;
    glm::vec2 uv_br;
};

struct SpriteInstance {
    glm::mat4 transform;
};
} // namespace effect::renderer::vulkan

#endif
