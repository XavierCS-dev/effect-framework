#include "effect_engine/ecs/ecs.h"
#include "engine_ecs/ecs_defs.hpp"
#include "engine_ecs/query.hpp"
#include "engine_ecs/world.hpp"
#include <print>

extern "C" {

void EfeEcsRegisterComponent(EfeEcsWorld* world,
                             EfeEcsCompInfo component_info) {
    world->world->register_component(component_info);
}

void EfeEcsRegisterSystem(EfeEcsWorld* world, EfeEcsCompID* components,
                          uint32_t length, EfeEcsSystem system) {
    world->world->register_system(std::span<EfeEcsCompID>(components, length),
                                  system);
}

void EfeEcsSpawnEntity(EfeEcsWorld* world, EfeEcsComp* components,
                       uint32_t length) {
    world->world->spawn_entity(std::span<EfeEcsComp>(components, length));
}

void EfeEcsDeleteEntity(EfeEcsWorld* world, EfeEcsEntID id) {
    world->world->delete_entity(id);
}

EfeEcsCompIter EfeEcsGetComponent(EfeEcsQuery* query, EfeEcsCompID component) {
    return query->component_data.get_component(component);
}

EfeEcsEntID EfeEcsGetEntity(EfeEcsQuery* query, uint32_t component_index) {
    return query->component_data.get_entity(component_index);
}
}
