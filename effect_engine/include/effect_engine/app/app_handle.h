#ifndef EFFECT_ENGINE_APP_HANDLE_H
#define EFFECT_ENGINE_APP_HANDLE_H

#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct EfeAppHandle EfeAppHandle;

typedef struct EfeAppAPI {
    void (*check_app_api)(const char* api_string);
    void (*set_app_name)(EfeAppHandle* app, const char* app_name);
    void (*set_resolution)(EfeAppHandle* app, uint32_t width, uint32_t height);
    void (*enable_debug_ui)(EfeAppHandle* app, bool enable);
    void (*enable_vsync)(EfeAppHandle* app, bool enable);
} EfeAppAPI;

#ifdef __cplusplus
}
#endif

#endif
