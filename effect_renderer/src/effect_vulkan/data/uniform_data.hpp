#ifndef EFFECT_RENDERER_UNIFORM_DATA_HPP
#define EFFECT_RENDERER_UNIFORM_DATA_HPP

#include "glm/ext/matrix_float4x4.hpp"
namespace effect::renderer::vulkan {

struct UniformData {
    // We don't want a projection matrix as projections aren't being used. View
    // is wanted though to shift the world
    glm::mat4 view_matrix;
};

} // namespace effect::renderer::vulkan

#endif
