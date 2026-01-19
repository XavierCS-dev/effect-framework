#ifndef EFFECT_ENGINE_ENGINE_BUILDER_HPP
#define EFFECT_ENGINE_ENGINE_BUILDER_HPP

#include "effect_engine/primitives/extent.h"
#include "effect_renderer/util/util_macros.hpp"
#include "engine_core/engine/engine.hpp"
#include <string>
namespace effect::engine {
class EngineBuilder {
  public:
    SETTER(std::string, app_name, name)
    SETTER(EfeExtent2D, desired_extent, extent)
    SETTER(bool, enable_debug_ui, enable)

    Engine build();

    std::string app_name;
    EfeExtent2D desired_extent{1280, 720};
    bool enable_debug_ui{};
};
} // namespace effect::engine

#endif
