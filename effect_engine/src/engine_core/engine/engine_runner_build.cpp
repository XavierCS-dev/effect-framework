#include "engine_core/engine/engine_runner.hpp"

using namespace effect::engine;

EngineRunner
EngineRunner::build([[maybe_unused]] const EngineRunnerDesc& desc) {
    return EfeEngineHandle(
        Engine::build(EngineDesc{.app_name = "Effect Engine",
                                 .desired_extent = {1920, 1080},
                                 .debug_ui = true}));
}
