#ifndef EFFECT_ENGINE_GAME_API_H
#define EFFECT_ENGINE_GAME_API_H

#include "effect_engine/app/app_handle.h"
#include "effect_engine/ecs/ecs.h"
#include "effect_engine/engine/engine_handle.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef void (*SceneInitPtr)(EfeEngineHandle*, EfeApiEngineScene*, EfeEcsWorld*,
                             EfeEcsApiInit*);

typedef void (*AppInitPtr)(EfeAppHandle*, EfeAppAPI*);

typedef void (*EcsInitPtr)(EfeEcsWorld* world, EfeEcsInitAPI* api);

typedef void (*EfeEcsSystem)(EfeEcsWorld* world, EfeEcsQuery* query,
                             EfeEcsApiSystem* system_api, double delta_time);

typedef void (*EfeEcsSystemInit)(EfeEcsWorld*, EfeEcsApiSystemInit*);

typedef void (*EfeEcsComponentInit)(EfeEcsWorld*, EfeEcsApiComponentInit*);

typedef struct EfeApiGameConfig {
    void* handle;
    AppInitPtr init_app;
} EfeApiGameConfig;

typedef struct EfeApiGameScene {
    void* handle;
    SceneInitPtr init_scene;
};

typedef struct EfeApiGameSystem {
    void* handle;
    EfeEcsSystem system;
    EfeEcsSystemInit init_system;
};

typedef struct EfeApiGameComponent {
    void* handle;
    EfeEcsComponentInit init_components;
};

#ifdef __cplusplus
}
#endif

#endif
