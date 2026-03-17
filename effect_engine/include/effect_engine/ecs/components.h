#ifndef EFFECT_ENGINE_COMPONENTS_H
#define EFFECT_ENGINE_COMPONENTS_H

// Used for declare component, needs the component ID typedef
#include "effect_engine/ecs/ecs.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DEFINE_COMPONENT(name, contents)                                       \
    typedef struct name {                                                      \
        contents                                                               \
    } name

#define DECLARE_COMPONENT(name) static EfeEcsCompID EfeEcsCompID##name

#define COMPONENT(name) EfeEcsCompID##name

#define REGISTER_COMPONENT(efe_ecs_world, efe_ecs_api, name)                   \
    do {                                                                       \
        efe_ecs_api->register_component(                                       \
            efe_ecs_world, (EfeEcsCompInfo){.size = sizeof(name)});            \
    } while (0)

// TODO: use in system files to load an already registered component into
// SYSTEM files. Components are registered in the component files!
#define LOAD_COMPONENT(efe_ecs_world, efe_ecs_api, component_name)             \
    do {                                                                       \
        COMPONENT(component_name) =                                            \
            efe_ecs_api->load_component(efe_ecs_world, "component_name");      \
    } while (0)

// Must not use do while as it returns a value
#define GET_COMPONENT(efe_ecs_query, efe_ecs_api, component_id)                \
    efe_ecs_api->get_component(efe_ecs_query, component_id)

#ifdef __cplusplus
}
#endif

#endif
