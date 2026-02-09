#include "effect_engine/app/app_handle.h"
#include "effect_engine/game/game_api.h"
#include "engine_core/app/app_handler.hpp"
#include "engine_core/engine/engine_runner.hpp"
#include "engine_util/dynamic_lib/lib_loader.hpp"

using namespace effect::engine;

EngineRunner
EngineRunner::build([[maybe_unused]] const EngineRunnerDesc& desc) {
    EfeGameAPI game_api = load_game_lib("./libgame");
    EfeAppAPI app_api{};
    EfeAppHandle app_handle{};
    app_api.set_app_name = EfeSetAppName;
    game_api.init_app(&app_handle, &app_api);
    auto runner = EngineRunner(
        EfeEngineHandle(Engine::build(EngineDesc{.app_name = app_handle.name,
                                                 .desired_extent = {1920, 1080},
                                                 .debug_ui = true})));
    runner.m_game_api = game_api;
    return runner;
}
