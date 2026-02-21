#ifndef EFFECT_ENGINE_ECS_H
#define EFFECT_ENGINE_ECS_H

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
// ECS won't touch the engine, the engine will be modified by registered
// callbacks
typedef void (*EfeEcsSystem)(EfeEcsQuery* query, EfeEcsRunAPI* run_api);

typedef struct EfeEcsCompInfo {
    EfeEcsCompID id;
    uint32_t size;
} EfeEcsCompInfo;

typedef struct EfeEcsComp {
    EfeEcsCompID id;
    void* data;
} EfeEcsComp;

typedef struct EfeEcsCompIter {
    void* data;
    uint32_t length;
} EfeEcsCompIter;

typedef struct EfeEcsInitAPI {
    void (*register_component)(EfeEcsWorld* world, EfeEcsCompInfo component);
    void (*register_system)(EfeEcsWorld* world, EfeEcsCompID* components,
                            uint32_t length, EfeEcsSystem system);
    void (*spawn_entity)(EfeEcsWorld* world, EfeEcsComp* components,
                         uint32_t length);

} EfeEcsInitAPI;

typedef struct EfeEcsRunAPI {
    void (*spawn_entity)(EfeEcsWorld* world, EfeEcsComp* components,
                         uint32_t length);
    EfeEcsCompIter (*get_component)(EfeEcsQuery* query, EfeEcsCompID component);
} EfeEcsRunAPI;

#ifdef __cplusplus
}
#endif

#endif
