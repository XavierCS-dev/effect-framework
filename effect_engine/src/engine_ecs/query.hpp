#ifndef EFFECT_ENGINE_QUERY_HPP
#define EFFECT_ENGINE_QUERY_HPP

#include "effect_engine/ecs/ecs.h"
#include <span>

extern "C" {

// TODO: Should be using the component data type
typedef struct EfeQuery {
    std::span<void*> component_data;
} EfeQuery;
}

#endif
