#ifndef EFFECT_VERTEX_API_H
#define EFFECT_VERTEX_API_H

#include "stdint.h"

#ifdef __cplusplus
static_assert(sizeof(float) == 4, "float is not 4 bytes in size!");
#else
_Static_assert(sizeof(float) == 4, "float is not 4 bytes in size!");
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Vertex {
    float position[3];
    float uv_x;
    float normal[3];
    float uv_y;
    float colour[4];
} Vertex;

typedef uint32_t Index;

#ifdef __cplusplus
}
#endif

#endif
