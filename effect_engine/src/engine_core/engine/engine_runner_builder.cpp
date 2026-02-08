#include "effect_engine/engine/engine_handle.h"
#include "engine_core/engine/engine.hpp"
#include "engine_core/engine/engine_runner.hpp"
#include "engine_core/engine/engine_runner_builder.hpp"

using namespace effect::engine;

EngineRunner EngineRunnerBuilder::build() {
    return EfeEngineHandle(
        Engine::build(EngineDesc{.app_name = "Effect Engine",
                                 .desired_extent = {1920, 1080},
                                 .debug_ui = true}));
}
