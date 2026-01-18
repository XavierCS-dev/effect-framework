#ifndef EFFECT_ENGINE_GAME_API_H
#define EFFECT_ENGINE_GAME_API_H

#include "effect_engine/engine/engine_handle.h"
extern "C" {

typedef void (*GameFuncPtr)(EfeEngineHandle*, EfeEngineAPI*);

typedef struct EfeGameAPI {
    void* handle;
    GameFuncPtr init_game;
    GameFuncPtr run_game;
    GameFuncPtr cleanup_game;
} EfeGameAPI;
}

#endif
