#ifndef EFFECT_VERTEX_H
#define EFFECT_VERTEX_H

#include "glm/ext/vector_float3.hpp"
#include "glm/ext/vector_float4.hpp"

namespace effect {

struct Vertex {
    glm::vec3 position;
    float uv_x;
    glm::vec3 normal;
    float uv_y;
    glm::vec4 colour;
};

} // namespace effect

#endif
