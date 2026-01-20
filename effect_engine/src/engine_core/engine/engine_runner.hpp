#ifndef EFFECT_ENGINE_ENGINE_RUNNER_HPP
#define EFFECT_ENGINE_ENGINE_RUNNER_HPP

#include "effect_engine/engine/engine_handle.h"
#include "effect_renderer/debug/debug_ui.hpp"
#include "engine_core/engine/engine_handler.hpp"
#include <effect_engine/game/game_api.h>
#include <expected>

namespace effect::engine {

class EngineRunner {
  public:
    EngineRunner(EfeEngineHandle engine_handle)
        : m_engine_handle{std::move(engine_handle)} {};

    void init();
    std::expected<int, std::string> run();

  private:
    EfeEngineHandle m_engine_handle;
    EfeEngineAPI m_engine_api{};
    EfeGameAPI m_game_api{};
    renderer::DebugInfo m_debug_info{};
};

} // namespace effect::engine

#endif
