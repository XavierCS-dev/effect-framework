#ifndef EFFECT_ENGINE_RENDER_COMPONENTS_H
#define EFFECT_ENGINE_RENDER_COMPONENTS_H

#include "effect_renderer/common.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct EfeEcsCompTransform {
    // Column major
    float transform[4][4];
} EfeEcsCompTransform;

typedef struct EfeEcsCompMesh {
    EfeMeshID mesh;
} EfeEcsCompMesh;

#ifdef __cplusplus
}
#endif

#endif
