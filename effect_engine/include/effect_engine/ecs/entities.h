#ifndef EFFECT_ENGINE_ENTITIES_H
#define EFFECT_ENGINE_ENTITIES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SPAWN_ENTITY(efe_ecs_world, efe_ecs_api, ...)                          \
    efe_ecs_api->spawn_entity(efe_ecs_world, __VA_ARGS__, UINT32_MAX)

#ifdef __cplusplus
}
#endif

#endif
