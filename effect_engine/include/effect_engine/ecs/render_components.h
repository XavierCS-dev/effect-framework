#ifndef EFFECT_ENGINE_RENDER_COMPONENTS_H
#define EFFECT_ENGINE_RENDER_COMPONENTS_H

#include "effect_renderer/common.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct EfeECSTransformComp {
    // Column major
    float transform[4][4];
} EfeTransformComp;

typedef struct EfeECSMeshComp {
    EfeMeshID mesh;
} EfeMeshComp;

#ifdef __cplusplus
}
#endif

#endif
