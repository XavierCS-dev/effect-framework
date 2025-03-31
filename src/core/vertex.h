#ifndef EFFECT_VERTEX_H
#define EFFECT_VERTEX_H

#include "glm/ext/vector_float3.hpp"
#include "glm/ext/vector_float4.hpp"

namespace effect {

struct Vertex {
    glm::vec3 position[3];
    float uv_x;
    glm::vec3 normal[3];
    float uv_y;
    glm::vec4 colour[4];
};

} // namespace effect

#endif
