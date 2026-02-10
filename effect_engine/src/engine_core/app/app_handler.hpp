#ifndef EFFECT_ENGINE_APP_HANDLER_HPP
#define EFFECT_ENGINE_APP_HANDLER_HPP

#include "effect_engine/app/app_handle.h"
#include "effect_engine/primitives/extent.h"
#include <string>

extern "C" {

typedef struct EfeAppHandle {
    std::string name{"Effect Engine"};
    EfeExtent2D window_resolution{1920, 1080};
    bool debug_ui{true};
    bool vsync{true};
} EfeAppHandle;

void EfeAppCheckAPI(const char* api_string);

void EfeAppSetName(EfeAppHandle* app, const char* name);

void EfeAppSetResolution(EfeAppHandle* app, uint32_t width, uint32_t height);

void EfeAppEnableDebugUI(EfeAppHandle* app, bool enable);

void EfeAppEnableVsync(EfeAppHandle* app, bool enable);
}

#endif
