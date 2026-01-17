#include "effect_renderer/debug/logger.hpp"
#include "engine_core/engine/engine.hpp"
#include "engine_core/engine/engine_runner.hpp"
#include "engine_core/engine/engine_runner_builder.hpp"
#include "stb_image.h"
#include <effect_renderer/renderer/instance_builder.hpp>
#include <effect_renderer/renderer/renderer_builder.hpp>
#include <engine_core/engine/engine_builder.hpp>
#include <engine_util/gltf/gltf_loader.hpp>

using namespace effect::engine;

int main(void) {

    auto engine_runner = EngineRunnerBuilder{}.build();

    engine_runner.init();
    auto run = engine_runner.run();
    if (!run) {
        effect::log_err(run.error(), std::source_location::current(), true);
    }
    return 0;
}
