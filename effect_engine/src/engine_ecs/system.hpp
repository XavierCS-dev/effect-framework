#ifndef EFFECT_ENGINE_SYSTEM_HPP
#define EFFECT_ENGINE_SYSTEM_HPP

#include "effect_engine/ecs/ecs.h"
#include "engine_ecs/archetype.hpp"
#include <unordered_set>
#include <vector>
namespace effect::engine {

struct SystemData {
    EfeEcsSystem system{nullptr};
    std::unordered_set<EfeEcsCompID> components{};
    std::unordered_set<ArchetypeID> archetypes{};
};

} // namespace effect::engine

#endif
