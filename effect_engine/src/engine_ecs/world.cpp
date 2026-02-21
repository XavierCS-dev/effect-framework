#include "effect_common/debug/logger.hpp"
#include "effect_engine/ecs/ecs.h"
#include "engine_ecs/archetype.hpp"
#include "engine_ecs/system.hpp"
#include "engine_ecs/world.hpp"
#include <algorithm>
#include <format>

using namespace effect::engine;

void World::register_component(EfeECSCompInfo info) {
    if (m_components.contains(info.id)) {
        effect::log_err(
            std::format("Component {} already registered!", info.id),
            std::source_location::current(), true);
    }
    m_components[info.id] = info;
}

void World::register_system(std::span<EfeECSCompID> components,
                            EfeECSSystem system) {
    if (components.size() == 0) {
        effect::log_err("Supplied 0 components!",
                        std::source_location::current(), true);
    }
    auto system_data = SystemData{.system = system, .components = {}};
    std::sort(components.begin(), components.end());
    system_data.components.append_range(components);

    // Is a vector..fine but, what happens when we need to update the
    // archetypes, how do we figure out which system to add a new archetype to
    // the cache to?
    m_systems.emplace_back(std::move(system_data));
}

void World::spawn_entity(std::span<EfeECSCompID> components) {
    // We need to find which archetype to put this entity into,
    // then we need to figure out how to delete the entity later

    // TODO: When creating a new entity in an archetype, supply default data.
    // Also the entity ID should be stored somewhere... it should also be
    // accessible via iterator
}
