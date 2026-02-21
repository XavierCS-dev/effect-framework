#ifndef EFFECT_ENGINE_ENGINE_RUNNER_HPP
#define EFFECT_ENGINE_ENGINE_RUNNER_HPP

#include "effect_engine/app/app_handle.h"
#include "effect_engine/ecs/ecs.h"
#include "effect_engine/engine/engine_handle.h"
#include "engine_core/engine/engine_handler.hpp"
#include <effect_engine/game/game_api.h>
#include <expected>

namespace effect::engine {

struct EngineRunnerDesc {};

class EngineRunner {
  public:
    EngineRunner(EfeEngineHandle engine_handle)
        : m_engine_handle{std::move(engine_handle)} {};

    static EngineRunner build(const EngineRunnerDesc& desc);

    void init();
    std::expected<int, std::string> run();

  private:
    EfeEngineHandle m_engine_handle;
    EfeEngineAPI m_engine_api{};
    EfeGameAPI m_game_api{};
    EfeEcsInitAPI m_ecs_init_api{};
    EfeEcsRunAPI m_ecs_run_api{};
};

} // namespace effect::engine

#endif
