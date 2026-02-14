#include "effect_common/debug/debug.hpp"
#include "effect_engine/primitives/extent.h"
#include "engine_core/app/app_handler.hpp"

const std::string ENGINE_API_VERSION = EFFECT_ENGINE_API_VER;

extern "C" {

void EfeAppCheckAPI(const char* api_string) {
    effect::verify(api_string, std::source_location::current(),
                   "Received nullptr API string");
    std::string user_api_string = api_string;
    effect::verify(
        ENGINE_API_VERSION == api_string, std::source_location::current(),
        std::format("Mimatched engine API version! Game: {}, Engine: {}",
                    api_string, ENGINE_API_VERSION));
}

void EfeAppSetName(EfeAppHandle* app, const char* name) {
    effect::verify(name, std::source_location::current(),
                   "Received nullptr app name string");
    app->name = name;
}

void EfeAppSetResolution(EfeAppHandle* app, uint32_t width, uint32_t height) {
    app->window_resolution = EfeExtent2D{.width = width, .height = height};
}

void EfeAppEnableDebugUI(EfeAppHandle* app, bool enable) {
    app->debug_ui = enable;
}

void EfeAppEnableVsync(EfeAppHandle* app, bool enable) { app->vsync = enable; }
}
