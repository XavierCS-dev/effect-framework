#ifndef EFFECT_RENDERER_RENDER_INSTANCE_DATA_HPP
#define EFFECT_RENDERER_RENDER_INSTANCE_DATA_HPP

#include "glm/ext/matrix_float4x4.hpp"
namespace effect::renderer {
struct RenderInstanceData {
    glm::mat4 transformation;
};
} // namespace effect::renderer

#endif
