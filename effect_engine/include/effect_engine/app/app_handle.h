#ifndef EFFECT_ENGINE_APP_HANDLE_H
#define EFFECT_ENGINE_APP_HANDLE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EfeAppHandle EfeAppHandle;

typedef struct EfeAppAPI {
    void (*set_app_name)(EfeAppHandle* app, const char* app_name);
} EfeAppAPI;

#ifdef __cplusplus
}
#endif

#endif
