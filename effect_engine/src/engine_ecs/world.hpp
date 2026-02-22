#ifndef EFFECT_ENGINE_WORLD_HPP
#define EFFECT_ENGINE_WORLD_HPP

#include "effect_engine/ecs/ecs.h"
#include "effect_engine/game/game_api.h"
#include "engine_ecs/archetype.hpp"
#include "engine_ecs/ecs_defs.hpp"
#include "engine_ecs/ecs_id.hpp"
#include "engine_ecs/system.hpp"
#include <memory>
#include <unordered_map>

namespace effect::engine {

class World {
  public:
    World() {
        m_ecs_init_api =
            EfeEcsInitAPI{.register_component = EfeEcsRegisterComponent,
                          .register_system = EfeEcsRegisterSystem,
                          .spawn_entity = EfeEcsSpawnEntity};
        m_ecs_run_api = EfeEcsRunAPI{.spawn_entity = EfeEcsSpawnEntity,
                                     .get_component = EfeEcsGetComponent};
    }

    void init(EfeEcsWorld& world, EfeGameAPI& game_api);

    void register_component(EfeEcsCompInfo info);
    void register_system(std::span<EfeEcsCompID> components,
                         EfeEcsSystem system);
    void advance_systems();
    void spawn_entity(std::span<EfeEcsComp> components);
    void delete_entity();

  private:
    std::unordered_map<EfeEcsCompID, EfeEcsCompInfo> m_components{};
    std::unordered_map<ArchetypeID, Archetype> m_archetypes{};
    IdGenerator m_entity_id_gen{};
    IdGenerator m_archetype_id_gen{};
    std::vector<SystemData> m_systems{};

  private:
    EfeEcsInitAPI m_ecs_init_api{};
    EfeEcsRunAPI m_ecs_run_api{};
};

} // namespace effect::engine

extern "C" {
typedef struct EfeEcsWorld {
    std::unique_ptr<effect::engine::World> world;
} EfeEcsWorld;
}

// namespace effect::engine

#endif
