#ifndef EFFECT_ENGINE_APP_HANDLER_HPP
#define EFFECT_ENGINE_APP_HANDLER_HPP

#include "effect_engine/app/app_handle.h"
#include <string>

extern "C" {

typedef struct EfeAppHandle {
    std::string name;
} EfeAppHandle;

void EfeSetAppName(EfeAppHandle* app, const char* name);
}

#endif
