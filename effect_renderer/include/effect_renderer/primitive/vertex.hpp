#ifndef EFFECT_RENDERER_VERTEX_HPP
#define EFFECT_RENDERER_VERTEX_HPP

#include "glm/ext/vector_float2.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/ext/vector_float4.hpp"

namespace effect::renderer {

using Index = uint32_t;

// Not sure if I need to pad this
struct Vertex {
    glm::vec4 position;
    glm::vec2 uv;
};

} // namespace effect::renderer

#endif
