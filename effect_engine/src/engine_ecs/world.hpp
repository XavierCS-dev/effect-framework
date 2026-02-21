#ifndef EFFECT_ENGINE_WORLD_HPP
#define EFFECT_ENGINE_WORLD_HPP

#include "effect_engine/ecs/ecs.h"
#include "engine_ecs/archetype.hpp"
#include "engine_ecs/system.hpp"
#include <set>
#include <unordered_map>

namespace effect::engine {

class World {
  public:
    World() {}
    void register_component(EfeEcsCompInfo info);
    void register_system(std::span<EfeEcsCompID> components,
                         EfeEcsSystem system);
    void spawn_entity(std::span<EfeEcsCompID> components);
    void delete_entity();

  private:
    std::unordered_map<EfeEcsCompID, EfeEcsCompInfo> m_components{};
    std::unordered_map<ArchetypeID, Archetype> m_archetypes{};
    std::vector<SystemData> m_systems{};
};
} // namespace effect::engine

#endif
