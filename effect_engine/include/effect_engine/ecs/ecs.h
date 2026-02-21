#ifndef EFFECT_ENGINE_ECS_H
#define EFFECT_ENGINE_ECS_H

#include <cstddef>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EfEcsSQuery EfeEcsQuery;
typedef struct EfeEcsRunAPI EfeEcsRunAPI;
typedef struct EfeEcsWorld EfeEcsWorld;
typedef uint32_t EfeEcsCompID;
typedef uint32_t EfeEcsEntID;
// ECS won't touch the engine, the engine will be modified by registered
// callbacks
typedef void (*EfeEcsSystem)(EfeEcsQuery* query, EfeEcsRunAPI* run_api);

typedef struct EfeEcsCompInfo {
    EfeEcsCompID id;
    size_t size;
} EfeEcsCompInfo;

typedef struct EfeEcsComp {
    EfeEcsCompID id{};
    void* data{nullptr};
} EfeEcsComp;

typedef struct EfeEcsCompIter {
    void* data;
    size_t length;
} EfeEcsCompIter;

// TODO: Register entities
typedef struct EfeEcsInitAPI {
    void (*register_component)(EfeEcsWorld* ecs, EfeEcsCompInfo component);
    void (*register_system)(EfeEcsWorld* ecs, EfeEcsCompID* components,
                            uint32_t length, EfeEcsSystem system);
    void (*spawn_entity)(EfeEcsWorld* ecs, EfeEcsCompID* components,
                         uint32_t length);

} EfeEcsInitAPI;

typedef struct EfeEcsRunAPI {
    void (*spawn_entity)(EfeEcsWorld* ecs, EfeEcsCompID* components,
                         uint32_t length);
    EfeEcsCompIter (*get_component)(EfeEcsQuery* query, EfeEcsCompID component);
} EfeEcsRunAPI;

#ifdef __cplusplus
}
#endif

#endif
