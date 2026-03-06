#ifndef EFFECT_ENGINE_ENGINE_HANDLE_H
#define EFFECT_ENGINE_ENGINE_HANDLE_H

#include "effect_common/common.h"
#include "effect_renderer/common.h"
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct EfeEngineHandle EfeEngineHandle;

typedef struct EfeEngineAPI {
    void (*set_camera_speed)(EfeEngineHandle* engine, float speed);
    void (*load_gltf)(EfeEngineHandle* engine, const char* path,
                      EfeModelAssetID id);
    void (*unload_gltf)(EfeEngineHandle* engine, EfeModelAssetID id);
    void (*load_mesh)(EfeEngineHandle* engine, const char* mesh_name,
                      EfeModelAssetID asset_id, EfeMeshID mesh_id);
    void (*unload_mesh)(EfeEngineHandle* engine, EfeMeshID id);
} EfeEngineAPI;

#ifdef __cplusplus
}
#endif

#endif
