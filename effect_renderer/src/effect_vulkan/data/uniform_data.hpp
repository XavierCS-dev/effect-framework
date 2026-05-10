#ifndef EFFECT_RENDERER_UNIFORM_DATA_HPP
#define EFFECT_RENDERER_UNIFORM_DATA_HPP

#include "glm/ext/matrix_float4x4.hpp"
namespace effect::renderer::vulkan {

struct UniformData {
    glm::mat4 projection_matrix;
    glm::mat4 view_matrix;
};

struct SpriteUniformData {
    glm::mat4 projection_matrix;
    glm::mat4 view_matrix;
};

} // namespace effect::renderer::vulkan

#endif
