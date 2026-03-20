#ifndef EFFECT_ENGINE_ENTITIES_H
#define EFFECT_ENGINE_ENTITIES_H

#include "effect_engine/ecs/ecs.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SPAWN_ENTITY(efe_ecs_world, efe_ecs_api, ...)                          \
    do {                                                                       \
        EfeEcsComp comps[] = {__VA_ARGS__};                                    \
        efe_ecs_api->spawn_entity(efe_ecs_world,                               \
                                  comps sizeof(comps) / sizeof(EfeEcsComp));   \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif
