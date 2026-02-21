#ifndef EFFECT_ENGINE_SYSTEM_HPP
#define EFFECT_ENGINE_SYSTEM_HPP

#include "effect_engine/ecs/ecs.h"
#include <vector>
namespace effect::engine {

struct SystemData {
    EfeEcsSystem system{nullptr};
    std::vector<EfeEcsCompID> components{};
};

} // namespace effect::engine

#endif
