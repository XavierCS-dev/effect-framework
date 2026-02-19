#ifndef EFFECT_ENGINE_QUERY_HPP
#define EFFECT_ENGINE_QUERY_HPP

#include "effect_engine/ecs/ecs.h"
#include "engine_ecs/component_data.hpp"
#include <span>

extern "C" {

// TODO: Should be using the component data type
typedef struct EfeECSQuery {
    std::span<effect::engine::ComponentData> component_data;
} EfeQuery;
}

#endif
