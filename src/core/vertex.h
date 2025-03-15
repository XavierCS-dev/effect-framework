#ifndef EFFECT_VERTEX_H
#define EFFECT_VERTEX_H

namespace effect {

struct Vertex {
    float position[3];
    float uv_x;
    float normal[3];
    float uv_y;
    float colour[4];
};

} // namespace effect

#endif
