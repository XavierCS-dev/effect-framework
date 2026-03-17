#ifndef EFFECT_ENGINE_SYSTEMS_H
#define EFFECT_ENGINE_SYSTEMS_H

#ifdef __cplusplus
extern "C" {
#endif

// Needed for NULL
#include "stddef.h"
#include <stdint.h>

#define SYSTEM
#define MODULE_INIT

#define REGISTER_SYSTEM(efe_ecs_world, efe_ecs_api, name, ...)                 \
    do {                                                                       \
        efe_ecs_api->register_system(efe_ecs_world, &name, __VA_ARGS__,        \
                                     UINT32_MAX);                              \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif
