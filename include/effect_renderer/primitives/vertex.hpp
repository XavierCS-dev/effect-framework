#ifndef EFFECT_VERTEX_H
#define EFFECT_VERTEX_H

#include "glm/ext/vector_float2.hpp"
#include "glm/ext/vector_float3.hpp"

namespace effect {

using Index = uint32_t;

// Not sure if I need to pad this
struct Vertex {
    glm::vec3 position;
    glm::vec2 uv;
};

} // namespace effect

#endif
