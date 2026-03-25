#ifndef EFFECT_ENGINE_GAME_API_H
#define EFFECT_ENGINE_GAME_API_H

#include "effect_engine/app/app_handle.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef void (*AppInitPtr)(EfeAppHandle*, EfeApiApp*);

typedef struct EfeApiGameConfig {
    void* handle;
    AppInitPtr init_app;
} EfeApiGameConfig;

#ifdef __cplusplus
}
#endif

#endif
