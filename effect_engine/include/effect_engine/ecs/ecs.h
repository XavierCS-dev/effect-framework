#ifndef EFFECT_ENGINE_ECS_H
#define EFFECT_ENGINE_ECS_H

#include "effect_engine/engine/engine_handle.h"
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EfeEcsQuery EfeEcsQuery;
typedef struct EfeEcsRunAPI EfeEcsRunAPI;
typedef struct EfeEcsWorld EfeEcsWorld;
typedef uint32_t EfeEcsCompID;
typedef uint32_t EfeEcsEntID;
typedef struct EfeApiEcsSystem EfeApiEcsSystem;
typedef struct EfeApiEcsSystemInit EfeApiEcsSystemInit;
typedef struct EfeApiEcsComponentInit EfeApiEcsComponentInit;
typedef struct EfeApiEcsSceneInit EfeApiEcsSceneInit;

typedef void (*EfeEcsSystem)(EfeEcsWorld* world, EfeEcsQuery* query,
                             EfeApiEcsSystem* system_api, double delta_time);

typedef void (*EfeEcsSystemInit)(EfeEcsWorld*, EfeApiEcsSystemInit*);

typedef void (*EfeEcsComponentInit)(EfeEcsWorld*, EfeApiEcsComponentInit*);

typedef void (*SceneInitPtr)(EfeEngineHandle* engine, EfeApiEcsSceneInit* api,
                             EfeEcsWorld* world);

typedef struct EfeEcsCompInfo {
    size_t size;
} EfeEcsCompInfo;

typedef struct EfeEcsComp {
    EfeEcsCompID id;
    void* data;
} EfeEcsComp;

typedef struct EfeEcsCompIter {
    void* data;
    uint32_t length;
} EfeEcsCompIter;

// Should this be split into scene, component and system init?

typedef struct EfeApiEcsComponentInit {
    void (*register_component)(EfeEcsWorld* world, EfeEcsCompInfo component);
} EfeApiEcsComponentInit;

typedef struct EfeApiEcsSystemInit {
    void (*register_system)(EfeEcsWorld* world, EfeEcsSystem system,
                            EfeEcsCompID component_ids[],
                            size_t component_count);
    EfeEcsCompID (*load_component)(EfeEcsWorld* world,
                                   const char* component_name);

} EfeEcsApiSystemInit;

typedef struct EfeApiEcsSceneInit {
    void (*spawn_entity)(EfeEcsWorld* world, EfeEcsComp components[],
                         size_t component_count);
} EfeApiEcsSceneInit;

typedef struct EfeApiEcsSystem {
    void (*spawn_entity)(EfeEcsWorld* world, EfeEcsComp* components,
                         uint32_t length);
    void (*delete_entity)(EfeEcsWorld* world, EfeEcsEntID entity);
    EfeEcsCompIter (*get_component)(EfeEcsQuery* query, EfeEcsCompID component);
    EfeEcsEntID (*get_entity)(EfeEcsQuery* query, uint32_t component_index);
} EfeApiEcsSystem;

typedef struct EfeApiGameScene {
    void* handle;
    SceneInitPtr init_scene;
} EfeApiGameScene;

typedef struct EfeApiGameSystem {
    void* handle;
    EfeEcsSystem system;
    EfeEcsSystemInit init_system;
} EfeApiGameSystem;

typedef struct EfeApiGameComponent {
    void* handle;
    EfeEcsComponentInit init_components;
} EfeApiGameComponent;

#ifdef __cplusplus
}
#endif

#endif
