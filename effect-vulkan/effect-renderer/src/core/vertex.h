#ifndef EFFECT_VERTEX_H
#define EFFECT_VERTEX_H

#include "glm/glm.hpp"

// this order to make it 16 byte aligned...
struct Vertex {
    glm::vec3 position;
    float uv_x;
    glm::vec3 normal;
    float uv_y;
    glm::vec4 colour;
};

#endif
