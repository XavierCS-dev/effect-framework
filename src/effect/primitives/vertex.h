#ifndef EFFECT_VERTEX_H
#define EFFECT_VERTEX_H

#include "glm/ext/vector_float2.hpp"
#include "glm/ext/vector_float3.hpp"

namespace effect {

// Not sure if I need to pad this
struct Vertex {
    glm::vec3 position;
    glm::vec2 uv;
    // Will be moved into submesh data later
    uint32_t texture_index;
    uint32_t sampler_index;
};

} // namespace effect

#endif
