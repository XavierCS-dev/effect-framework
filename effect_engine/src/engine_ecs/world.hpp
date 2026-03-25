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
#include <vector>

namespace effect::engine {

class World {
  public:
    World() {
        /*
          m_ecs_init_api =
              EfeEcsInitAPI{.register_component = EfeEcsRegisterComponent,
                            .register_system = EfeEcsRegisterSystem,
                            .spawn_entity = EfeEcsSpawnEntity};
          m_ecs_run_api = EfeEcsRunAPI{.spawn_entity = EfeEcsSpawnEntity,
                                       .delete_entity = EfeEcsDeleteEntity,
                                       .get_component = EfeEcsGetComponent,
                                       .get_entity = EfeEcsGetEntity};
                                     */
    }

    void init(EfeEcsWorld& world);

    void register_component(EfeEcsCompInfo info);
    void register_system(std::span<EfeEcsCompID> components,
                         EfeEcsSystem system);
    void advance_systems(double delta_time);
    void spawn_entity(std::span<EfeEcsComp> components);
    void delete_entity(EfeEcsEntID id);
    EfeEcsCompID get_component_id(const char* component_name);
    const std::vector<Archetype*>& query_renderable() const;
    // Clears entity data while preserving allocations
    void clear();
    // Clears entity data and shrinks allocations, while removing empty
    // archetypes
    void reset();
    void delete_empty_archetypes();

  private:
    std::unordered_map<EfeEcsCompID, EfeEcsCompInfo> m_components{};
    std::unordered_map<std::string, EfeEcsCompID> m_component_ids{};
    std::unordered_map<ArchetypeID, Archetype> m_archetypes{};
    std::unordered_map<EfeEcsEntID, Archetype&> m_entities{};
    IdGenerator m_entity_id_gen{};
    IdGenerator m_archetype_id_gen{};
    std::vector<SystemData> m_systems{};
    std::vector<Archetype*> m_renderable{};

  private:
    EfeEcsWorld* m_world_ptr{nullptr};
};

} // namespace effect::engine

extern "C" {
typedef struct EfeEcsWorld {
    std::unique_ptr<effect::engine::World> world;
} EfeEcsWorld;
}

// namespace effect::engine

#endif
