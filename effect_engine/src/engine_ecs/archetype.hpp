#ifndef EFFECT_ENGINE_ARCHETYPE_HPP
#define EFFECT_ENGINE_ARCHETYPE_HPP

#include "engine_ecs/component_data.hpp"
namespace effect::engine {

using ArchetypeID = uint32_t;

struct Archetype {
    ArchetypeID id;
    ComponentData component_data;
};

} // namespace effect::engine

#endif
