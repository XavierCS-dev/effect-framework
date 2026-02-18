#ifndef EFFECT_ENGINE_ECS_H
#define EFFECT_ENGINE_ECS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EfeQuery EfeQuery;
typedef struct EfeECSRunAPI EfeECSRunAPI;

typedef uint32_t EfeComponentID;
// ECS won't touch the engine, the engine will be modified by registered
// callbacks
typedef void (*System)(EfeQuery* query, EfeECSRunAPI* run_api);

typedef struct EfeComponentIterator {
    void* data;
    uint32_t length;
} EfeComponentIterator;

// TODO: Register entities
typedef struct EfeEcsInitAPI {
    void (*register_component)(EfeComponentID component);
    void (*register_system)(EfeComponentID* components, uint32_t length,
                            System system);
} EfeEcsInitAPI;

typedef struct EfeECSRunAPI {
    EfeComponentIterator (*get_component)(EfeQuery* query,
                                          EfeComponentID component);
} EfeECSRunAPI;

#ifdef __cplusplus
}
#endif

#endif
