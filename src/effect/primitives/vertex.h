#ifndef EFFECT_VERTEX_H
#define EFFECT_VERTEX_H

#include "glm/ext/vector_float3.hpp"
#include "glm/ext/vector_float4.hpp"

namespace effect {

// Not sure if I need to pad this
struct Vertex {
    glm::vec4 colour;
    glm::vec3 position;
};

} // namespace effect

#endif
