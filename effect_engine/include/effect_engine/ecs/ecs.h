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
typedef void (*EfeEcsSystem)(EfeEcsWorld* world, EfeEcsQuery* query,
                             EfeEcsRunAPI* run_api, double delta_time);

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

typedef struct EfeEcsInitAPI {
    void (*register_component)(EfeEcsWorld* world, EfeEcsCompInfo component);
    void (*register_system)(EfeEcsWorld* world, EfeEcsSystem system,
                            EfeEcsCompID component_ids[],
                            size_t component_count);
    void (*spawn_entity)(EfeEcsWorld* world, EfeEcsComp components[],
                         size_t component_count);
    EfeEcsCompID (*load_component)(EfeEcsWorld* world,
                                   const char* component_name);
} EfeEcsInitAPI;

typedef struct EfeEcsRunAPI {
    void (*spawn_entity)(EfeEcsWorld* world, EfeEcsComp* components,
                         uint32_t length);
    void (*delete_entity)(EfeEcsWorld* world, EfeEcsEntID entity);
    EfeEcsCompIter (*get_component)(EfeEcsQuery* query, EfeEcsCompID component);
    EfeEcsEntID (*get_entity)(EfeEcsQuery* query, uint32_t component_index);
} EfeEcsRunAPI;

#ifdef __cplusplus
}
#endif

#endif
