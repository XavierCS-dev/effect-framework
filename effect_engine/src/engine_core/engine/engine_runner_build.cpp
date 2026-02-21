#include "effect_engine/app/app_handle.h"
#include "effect_engine/ecs/ecs.h"
#include "effect_engine/game/game_api.h"
#include "effect_renderer/common.h"
#include "engine_core/app/app_handler.hpp"
#include "engine_core/engine/engine_runner.hpp"
#include "engine_ecs/ecs_defs.hpp"
#include "engine_util/dynamic_lib/lib_loader.hpp"

using namespace effect::engine;

EngineRunner
EngineRunner::build([[maybe_unused]] const EngineRunnerDesc& desc) {
    EfeGameAPI game_api = load_game_lib("./libgame");
    EfeAppAPI app_api{};
    EfeAppHandle app_handle{};
    app_api.set_app_name = EfeAppSetName;
    app_api.check_app_api = EfeAppCheckAPI;
    app_api.set_resolution = EfeAppSetResolution;
    app_api.enable_debug_ui = EfeAppEnableDebugUI;
    app_api.enable_vsync = EfeAppEnableVsync;
    game_api.init_app(&app_handle, &app_api);
    auto runner = EngineRunner(EfeEngineHandle(Engine::build(EngineDesc{
        .app_name = app_handle.name,
        .desired_extent = app_handle.window_resolution,
        .debug_ui = app_handle.debug_ui,
        .present_mode = app_handle.vsync ? EFE_PRESENT_MODE_VSYNC
                                         : EFE_PRESENT_MODE_UNLOCKED})));
    runner.m_game_api = game_api;
    runner.m_ecs_init_api =
        EfeEcsInitAPI{.register_component = EfeEcsRegisterComponent,
                      .register_system = EfeEcsRegisterSystem,
                      .spawn_entity = EfeEcsSpawnEntity};
    runner.m_ecs_run_api = EfeEcsRunAPI{.spawn_entity = EfeEcsSpawnEntity,
                                        .get_component = EfeEcsGetComponent};

    return runner;
}
