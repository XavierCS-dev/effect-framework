#ifndef EFFECT_ENGINE_ECS_DEFS_HPP
#define EFFECT_ENGINE_ECS_DEFS_HPP

#include "effect_engine/ecs/ecs.h"

namespace effect::engine {
class EcsWorld;
}

extern "C" {

void EfeEcsRegisterComponent(EfeEcsWorld* world, EfeEcsCompInfo component_info);

void EfeEcsRegisterSystem(EfeEcsWorld* world, EfeEcsSystem system,
                          EfeEcsCompID component_ids[], size_t component_count);

void EfeEcsSpawnEntity(EfeEcsWorld* world, EfeEcsComp components[],
                       size_t component_count);

EfeEcsCompID EfeEcsLoadComponent(EfeEcsWorld* world,
                                 const char* component_name);

void EfeEcsDeleteEntity(EfeEcsWorld* world, EfeEcsEntID id);

EfeEcsCompIter EfeEcsGetComponent(EfeEcsQuery* query, EfeEcsCompID component);

EfeEcsEntID EfeEcsGetEntity(EfeEcsQuery* query, uint32_t component_index);
}

#endif
