#ifndef EFFECT_ENGINE_ARCHETYPE_HPP
#define EFFECT_ENGINE_ARCHETYPE_HPP

#include "effect_engine/ecs/ecs.h"
#include "engine_ecs/component_data.hpp"
#include <set>
#include <unordered_set>
namespace effect::engine {

using ArchetypeID = uint32_t;
using ArchetypeSet = std::unordered_set<ArchetypeID>;

struct Archetype {
    ArchetypeID id;
    ComponentData component_data;
};

} // namespace effect::engine

#endif
