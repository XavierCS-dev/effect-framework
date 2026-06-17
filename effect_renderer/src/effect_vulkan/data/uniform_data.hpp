#ifndef EFFECT_RENDERER_UNIFORM_DATA_HPP
#define EFFECT_RENDERER_UNIFORM_DATA_HPP

#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float2.hpp"
namespace effect::renderer::vulkan {

struct UniformData {
    // We don't want a projection matrix as projections aren't being used. View
    // is wanted though to shift the world
    glm::mat4 view_matrix;
    glm::vec2 screen_dims;
    float resolution_scale;
    float sprite_scale;
};

} // namespace effect::renderer::vulkan

#endif
