#ifndef EFFECT_ENGINE_ENGINE_HANDLER_HPP
#define EFFECT_ENGINE_ENGINE_HANDLER_HPP

#include "engine_core/engine/engine.hpp"
#include <effect_engine/engine/engine_handle.h>
extern "C" {
typedef struct EfeEngineHandle {
    effect::engine::Engine engine;
} EfeEngineHandle;

void EfeEngineSetCameraSpeed(EfeEngineHandle* engine, float speed);

void EfeEngineLoadGLTF(EfeEngineHandle* engine, const char* path,
                       EfeModelAssetID id);

void EfeEngineUnloadGLTF(EfeEngineHandle* engine, EfeModelAssetID id);
}

#endif
