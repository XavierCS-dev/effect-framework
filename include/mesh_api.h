#ifndef EFFECT_MESH_API_H
#define EFFECT_MESH_API_H

#include "vertex_api.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// This is temporary (vertex and index)

typedef struct RawMesh {
    Vertex *vertices;
    Index *indices;
    uint32_t vertex_count;
    uint32_t index_count;
} RawMesh;

#ifdef __cplusplus
}
#endif

#endif
