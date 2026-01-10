#include "effect_renderer/debug/logger.hpp"
#include "engine_core/engine/engine.hpp"
#include "stb_image.h"
#include <effect_renderer/gltf/gltf_loader.hpp>
#include <effect_renderer/renderer/instance_builder.hpp>
#include <effect_renderer/renderer/renderer_builder.hpp>
#include <engine_core/engine/engine_builder.hpp>

using namespace effect::engine;

int main(void) {
    Engine engine = EngineBuilder{}
                        .set_app_name("Memes")
                        .set_desired_extent({1920, 1090})
                        .build();
    engine.init();
    auto run = engine.run();
    if (!run) {
        effect::log_err(run.error(), std::source_location::current(), true);
    }
    return 0;
}
