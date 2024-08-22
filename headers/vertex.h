#ifndef EFFECT_VERTEX_H
#define EFFECT_VERTEX_H

#include "glm/glm.hpp"

struct Vertex {
    glm::vec4 colour;
    glm::vec3 normal;
    glm::vec3 position;
    float uv_x;
    float uv_y;
};

#endif
