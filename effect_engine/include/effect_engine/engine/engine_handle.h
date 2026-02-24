#ifndef EFFECT_ENGINE_ENGINE_HANDLE_H
#define EFFECT_ENGINE_ENGINE_HANDLE_H

#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct EfeEngineHandle EfeEngineHandle;

typedef struct EfeEngineAPI {
    void (*set_camera_speed)(EfeEngineHandle* engine_handle, float speed);
} EfeEngineAPI;

#ifdef __cplusplus
}
#endif

#endif
