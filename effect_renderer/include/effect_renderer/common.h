#ifndef EFFECT_RENDERER_COMMON_H
#define EFFECT_RENDERER_COMMON_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
typedef struct EfeGenIndex {
    uint32_t index;
    uint32_t generation;
} EfeGenIndex;

typedef EfeGenIndex EfeBufferID;
typedef EfeGenIndex EfeTextureID;
typedef EfeGenIndex EfeMaterialID;
typedef EfeGenIndex EfePipelineID;
typedef EfeGenIndex EfeTransformID;
typedef EfeGenIndex EfeRenderObjectID;
typedef EfeGenIndex EfeSamplerID;
typedef EfeGenIndex EfeMeshID;
typedef EfeGenIndex EfeNodeID;
typedef EfeGenIndex EfeRenderInstanceBlockID;

enum EfePresentMode {
    EFE_PRESENT_MODE_VSYNC,
    EFE_PRESENT_MODE_UNLOCKED,
};

#ifdef __cplusplus
}
#endif

#endif
