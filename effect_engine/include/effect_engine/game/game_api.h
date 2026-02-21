#ifndef EFFECT_ENGINE_GAME_API_H
#define EFFECT_ENGINE_GAME_API_H

#include "effect_engine/app/app_handle.h"
#include "effect_engine/ecs/ecs.h"
#include "effect_engine/engine/engine_handle.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef void (*GameFuncPtr)(EfeEngineHandle*, EfeEngineAPI*);

typedef void (*AppInitPtr)(EfeAppHandle*, EfeAppAPI*);

typedef void (*EcsInitPtr)(EfeEcsWorld* world, EfeEcsInitAPI* api);

typedef struct EfeGameAPI {
    // Handle is the handle to game dynamic library
    void* handle;
    AppInitPtr init_app;
    GameFuncPtr init_game;
    GameFuncPtr cleanup_game;
    EcsInitPtr init_ecs;
} EfeGameAPI;

#ifdef __cplusplus
}
#endif

#endif
