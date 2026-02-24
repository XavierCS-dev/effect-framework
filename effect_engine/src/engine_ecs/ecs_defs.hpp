#ifndef EFFECT_ENGINE_ECS_DEFS_HPP
#define EFFECT_ENGINE_ECS_DEFS_HPP

#include "effect_engine/ecs/ecs.h"

namespace effect::engine {
class EcsWorld;
}

extern "C" {

void EfeEcsRegisterComponent(EfeEcsWorld* world, EfeEcsCompInfo component_info);

void EfeEcsRegisterSystem(EfeEcsWorld* world, EfeEcsCompID* components,
                          uint32_t length, EfeEcsSystem system);

void EfeEcsSpawnEntity(EfeEcsWorld* world, EfeEcsComp* components,
                       uint32_t length);

void EfeEcsDeleteEntity(EfeEcsWorld* world, EfeEcsEntID id);

EfeEcsCompIter EfeEcsGetComponent(EfeEcsQuery* query, EfeEcsCompID component);

EfeEcsEntID EfeEcsGetEntity(EfeEcsQuery* query, uint32_t component_index);
}

#endif
