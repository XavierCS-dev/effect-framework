#ifndef EFFECT_RENDERER_UNIFORM_DATA_HPP
#define EFFECT_RENDERER_UNIFORM_DATA_HPP

#include "glm/ext/matrix_float4x4.hpp"
namespace effect::renderer {

struct UniformData {
    glm::mat4 projection_matrix;
    glm::mat4 view_matrix;
};

struct SpriteUniformData {
    uint32_t __placeholder;
};

} // namespace effect::renderer

#endif
