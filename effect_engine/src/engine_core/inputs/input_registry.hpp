#ifndef EFFECT_ENGINE_INPUT_REGISTRY_H
#define EFFECT_ENGINE_INPUT_REGISTRY_H

#include "SDL3/SDL_events.h"
#include "SDL3/SDL_keycode.h"
#include <array>
#include <effect_renderer/util/util_macros.hpp>
namespace effect::engine {

struct Bindings {
    SDL_Keycode cam_forward_bind;
    SDL_Keycode cam_backward_bind;
    SDL_Keycode cam_right_bind;
    SDL_Keycode cam_left_bind;
};

enum class Action : uint32_t {
    eCameraForward,
    eCameraBackward,
    eCameraRight,
    eCameraLeft,
    COUNT,
};

struct MouseState {
    float xrel;
    float yrel;
};

class InputRegistry {
  public:
    GETTER(mouse_state)

    bool check_action(Action action) const;

    void process_event(const SDL_Event& event);

    void refresh();

    Bindings bindings;

  public:
    std::array<bool, static_cast<uint32_t>(Action::COUNT)> m_actions;
    MouseState m_mouse_state;
};
} // namespace effect::engine

#endif
