#include "effect_engine/ecs/ecs.h"
#include "engine_ecs/ecs_defs.hpp"
#include "engine_ecs/query.hpp"
#include "engine_ecs/world.hpp"
#include <cstdarg>
#include <cstdint>
#include <print>
#include <span>

extern "C" {

/*
void EfeEcsRegisterComponent(EfeEcsWorld* world,
                             EfeEcsCompInfo component_info) {
    world->world->register_component(component_info);
}

void EfeEcsRegisterSystem(EfeEcsWorld* world, EfeEcsSystem system,
                          EfeEcsCompID component_ids[],
                          size_t component_count) {
    if (component_count == 0) {
        return;
    }
    world->world->register_system(
        std::span<EfeEcsCompID>(component_ids, component_count), system);
}

void EfeEcsSpawnEntity(EfeEcsWorld* world, EfeEcsComp components[],
                       size_t component_count) {
    world->world->spawn_entity(
        std::span<EfeEcsComp>(components, component_count));
}

EfeEcsCompID EfeEcsLoadComponent(EfeEcsWorld* world,
                                 const char* component_name) {
    return world->world->get_component_id(component_name);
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

*/
}
