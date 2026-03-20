#ifndef EFFECT_ENGINE_SYSTEMS_H
#define EFFECT_ENGINE_SYSTEMS_H

#ifdef __cplusplus
extern "C" {
#endif

// Needed for NULL
#include "effect_engine/ecs/ecs.h"
#include "stddef.h"
#include <stdint.h>

#define SYSTEM
#define MODULE_INIT

#define REGISTER_SYSTEM(efe_ecs_world, efe_ecs_api, name, ...)                 \
    do {                                                                       \
        EfeEcsCompID ids[] = {__VA_ARGS__};                                    \
        efe_ecs_api->register_system(efe_ecs_world, &name, ids,                \
                                     sizeof(ids) / sizeof(EfeEcsCompID));      \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif
