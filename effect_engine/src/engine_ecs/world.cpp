#include "effect_common/debug/debug.hpp"
#include "effect_common/debug/logger.hpp"
#include "effect_engine/ecs/ecs.h"
#include "effect_engine/ecs/render_components.h"
#include "effect_engine/game/game_api.h"
#include "engine_ecs/archetype.hpp"
#include "engine_ecs/component_data.hpp"
#include "engine_ecs/query.hpp"
#include "engine_ecs/system.hpp"
#include "engine_ecs/world.hpp"
#include <algorithm>
#include <format>
#include <print>

using namespace effect::engine;

void World::init(EfeEcsWorld& world, EfeGameAPI& game_api) {
    register_component({.id = 0, .size = sizeof(EfeECSTransformComp)});
    register_component({.id = 1, .size = sizeof(EfeECSMeshComp)});
    game_api.init_ecs(&world, &m_ecs_init_api);
    m_world_ptr = &world;
}

void World::register_component(EfeEcsCompInfo info) {
    if (m_components.contains(info.id)) {
        effect::log_err(
            std::format("Component {} already registered!", info.id),
            std::source_location::current(), true);
    }
    m_components[info.id] = info;
}

void World::register_system(std::span<EfeEcsCompID> components,
                            EfeEcsSystem system) {
    if (components.size() == 0) {
        effect::log_err("Supplied 0 components!",
                        std::source_location::current(), true);
    }
    auto system_data = SystemData{.system = system, .components = {}};
    std::sort(components.begin(), components.end());
    system_data.components.insert_range(components);

    // Is a vector..fine but, what happens when we need to update the
    // archetypes, how do we figure out which system to add a new archetype to
    // the cache to?
    m_systems.emplace_back(std::move(system_data));
}

void World::spawn_entity(std::span<EfeEcsComp> components) {
    // Sorting so that the signature of systems and entities are always the same
    std::sort(components.begin(), components.end(),
              [](auto& a, auto& b) { return a.id < b.id; });

    auto entity_id = m_entity_id_gen.get_id();

    Archetype* inserted_archetype{};
    bool inserted = false;
    for (auto& archetype : m_archetypes) {
        auto& comp_data = archetype.second.component_data;
        auto match = true;
        for (auto& component : components) {
            if (!comp_data.contains_component(component.id)) {
                match = false;
                break;
            }
        }

        if (match) {
            comp_data.insert_entity(entity_id, components);
            inserted = true;
            inserted_archetype = &archetype.second;
            break;
        }
    }

    if (!inserted) {
        std::vector<EfeEcsCompInfo> infos{};
        for (auto& component : components) {
            infos.push_back(m_components.at(component.id));
        }
        auto archetype_id = m_archetype_id_gen.get_id();
        auto comp_data = ComponentData(infos);
        comp_data.insert_entity(entity_id, components);
        m_archetypes.insert_or_assign(
            archetype_id, Archetype{.id = archetype_id,
                                    .component_data = std::move(comp_data)});

        for (auto& system : m_systems) {
            uint32_t matches = 0;
            for (auto& info : infos) {
                if (system.components.contains(info.id)) {
                    matches += 1;
                }
            }
            if (matches == system.components.size()) {
                system.archetypes.insert(archetype_id);
            }
        }
        inserted_archetype = &m_archetypes.at(archetype_id);
    }
    m_entities.insert({entity_id, *inserted_archetype});
}

void World::delete_entity(EfeEcsEntID id) {
    effect::verify(m_entities.contains(id), std::source_location::current(),
                   std::format("Tried to remove invalid entity ID: {}", id));
    auto& archetype = m_entities.at(id);
    archetype.component_data.delete_entity(id);
    m_entities.erase(id);
}

void World::advance_systems() {
    // Need to query components for each system
    // Luckily each system caches the archetypes it needs to run over!
    for (auto& system : m_systems) {
        // Using Archetype hashes and indexing is not optimal but storing
        // pointers or references could be dangerous. More research needed.
        for (auto archetype_id : system.archetypes) {
            [[maybe_unused]]
            auto& archetype = m_archetypes.at(archetype_id);
            auto query =
                EfeEcsQuery{.component_data = archetype.component_data};
            system.system(m_world_ptr, &query, &m_ecs_run_api);
        }
    }
}

void World::clear() {
    m_entities.clear();
    for (auto& archetype : m_archetypes) {
        archetype.second.component_data.clear();
    }
}

void World::delete_empty_archetypes() {
    std::vector<ArchetypeID> to_remove{};
    for (auto& archetype : m_archetypes) {
        if (archetype.second.component_data.length() == 0) {
            to_remove.push_back(archetype.second.id);
        }
    }

    for (auto& system : m_systems) {
        for (auto id : to_remove) {
            if (system.archetypes.contains(id)) {
                system.archetypes.erase(id);
            }
        }
    }

    // In theory, entity archetype map only contains non-empty archetypes,
    // therefore we don't need to iterate over it. However, going to add a debug
    // mode check to make sure!

#ifndef NDEBUG
    for (auto& entity : m_entities) {
        for (auto archetype : to_remove) {
            if (entity.second.id == archetype) {
                effect::log_err("Detected entity with dead archetype",
                                std::source_location::current(), true);
            }
        }
    }
#endif

    for (auto id : to_remove) {
        m_archetypes.erase(id);
    }
}

void World::reset() {
    m_entities.clear();
    delete_empty_archetypes();
    for (auto& archetype : m_archetypes) {
        archetype.second.component_data.reset();
    }
}
