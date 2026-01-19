#include "effect_engine/engine/engine_handle.h"
#include "engine_core/engine/engine_builder.hpp"
#include "engine_core/engine/engine_runner.hpp"
#include "engine_core/engine/engine_runner_builder.hpp"
#include <utility>

using namespace effect::engine;

EngineRunner EngineRunnerBuilder::build() {

    return EfeEngineHandle{EngineBuilder{}
                               .set_app_name("Effect Engine")
                               .set_enable_debug_ui(true)
                               .set_desired_extent({1920, 1080})
                               .build()};
}
