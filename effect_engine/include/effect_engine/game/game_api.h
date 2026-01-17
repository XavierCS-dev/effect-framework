#ifndef EFFECT_ENGINE_GAME_API
#define EFFECT_ENGINE_GAME_API

#include "effect_engine/engine/engine_handle.h"
extern "C" {
typedef struct EfeGameAPI {
    void* handle;
    void (*init_game)(EfeEngineHandle*, EfeEngineAPI*);
} EfeGameAPI;
}

#endif
