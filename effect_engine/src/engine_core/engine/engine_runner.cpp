#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_keycode.h"
#include "SDL3/SDL_mouse.h"
#include "SDL3/SDL_timer.h"
#include "SDL3/SDL_vulkan.h"
#include "effect_engine/engine/engine_handle.h"
#include "effect_engine/game/game_api.h"
#include "effect_vulkan/constants.h"
#include "engine_core/engine/engine_handler.hpp"
#include "engine_core/engine/engine_runner.hpp"
#include "engine_util/dynamic_lib/lib_loader.hpp"
#include <dlfcn.h>
#include <expected>
#include <print>

using namespace effect::engine;

void EngineRunner::init() {
    m_engine_handle.engine.init();
    m_engine_api.set_camera_speed = EfeSetCameraSpeed;
    m_game_api = load_game_lib("./libgame");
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
    double delta_time =
        static_cast<double>((SDL_GetTicksNS() - previous_time)) / 1000000000;
    double accumulated_time = 0.0;
    while (engine.running()) {
        engine.begin_frame(frame);
        SDL_Event event;
        current_time = SDL_GetTicksNS();
        delta_time =
            static_cast<double>(current_time - previous_time) / 1000000000;
        accumulated_time += delta_time;
        previous_time = current_time;
        while (SDL_PollEvent(&event)) {
            engine.process_event(event);
        }

        engine.process_inputs(frame, delta_time);
        m_game_api.run_game(&m_engine_handle, &m_engine_api);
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
