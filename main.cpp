#include "effect_common/debug/logger.hpp"
#include "engine_core/engine/engine_runner.hpp"
#include "stb_image.h"
#include <engine_util/gltf/gltf_loader.hpp>

using namespace effect::engine;

int main(void) {

    auto engine_runner = EngineRunner::build({});

    engine_runner.init();
    auto run = engine_runner.run();
    if (!run) {
        effect::log_err(run.error(), std::source_location::current(), true);
    }
    return 0;
}
