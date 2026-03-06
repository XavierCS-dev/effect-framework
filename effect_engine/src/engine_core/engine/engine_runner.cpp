#include "SDL3/SDL_events.h"
#include "SDL3/SDL_timer.h"
#include "effect_engine/engine/engine_handle.h"
#include "effect_engine/game/game_api.h"
#include "engine_core/engine/engine_handler.hpp"
#include "engine_core/engine/engine_runner.hpp"
#include "engine_util/dynamic_lib/lib_loader.hpp"
#include <dlfcn.h>
#include <expected>
#include <unistd.h>

using namespace effect::engine;

void EngineRunner::init() {
    // need to load game lib HERE, then call init app,
    // THEN init engine..
    m_engine_handle.engine.init(m_game_api);
    m_engine_api.set_camera_speed = EfeEngineSetCameraSpeed;
    m_engine_api.load_gltf = EfeEngineLoadGLTF;
    m_engine_api.unload_gltf = EfeEngineUnloadGLTF;
    m_engine_api.load_mesh = EfeEngineLoadMesh;
    m_game_api.init_game(&m_engine_handle, &m_engine_api);
}

std::expected<int, std::string> EngineRunner::run() {
    auto& engine = m_engine_handle.engine;
    if (!engine.initialised()) {
        return std::unexpected<std::string>("Engine was not initialised!");
    }
    uint64_t frame{0};
    auto previous_time = SDL_GetTicksNS();
    auto current_time = SDL_GetTicksNS();
    [[maybe_unused]]
    double delta_time =
        static_cast<double>((SDL_GetTicksNS() - previous_time)) / 1000000000;
    while (engine.running()) {
        engine.begin_frame(frame);
        SDL_Event event;
        current_time = SDL_GetTicksNS();
        delta_time =
            static_cast<double>(current_time - previous_time) / 1000000000;
        previous_time = current_time;
        while (SDL_PollEvent(&event)) {
            engine.process_event(event);
        }

        engine.process_inputs(delta_time);
        engine.update();
        engine.draw();
        ++frame;
    }
    engine.idle();
    m_game_api.cleanup_game(&m_engine_handle, &m_engine_api);
    unload_game_lib(m_game_api);
    engine.destroy();
    return 0;
}
