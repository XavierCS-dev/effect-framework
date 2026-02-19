#ifndef EFFECT_ENGINE_ECS_H
#define EFFECT_ENGINE_ECS_H

#include <cstddef>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EfeECSQuery EfeECSQuery;
typedef struct EfeECSRunAPI EfeECSRunAPI;
typedef struct EfeECSWorld EfeECSWorld;

typedef uint32_t EfeECSCompID;
// ECS won't touch the engine, the engine will be modified by registered
// callbacks
typedef void (*EfeECSSystem)(EfeECSQuery* query, EfeECSRunAPI* run_api);

typedef struct EfeECSCompInfo {
    EfeECSCompID id;
    size_t size;
} EfeECSCompInfo;

typedef struct EfeECSCompIter {
    void* data;
    size_t length;
} EfeECSCompIter;

// TODO: Register entities
typedef struct EfeEcsInitAPI {
    void (*register_component)(EfeECSWorld* ecs, EfeECSCompInfo component);
    void (*register_system)(EfeECSWorld* ecs, EfeECSCompID* components,
                            uint32_t length, EfeECSSystem system);
    void (*spawn_entity)(EfeECSWorld* ecs, EfeECSCompID* components,
                         uint32_t length);

} EfeEcsInitAPI;

typedef struct EfeECSRunAPI {
    void (*spawn_entity)(EfeECSWorld* ecs, EfeECSCompID* components,
                         uint32_t length);
    EfeECSCompIter (*get_component)(EfeECSQuery* query, EfeECSCompID component);
} EfeECSRunAPI;

#ifdef __cplusplus
}
#endif

#endif
