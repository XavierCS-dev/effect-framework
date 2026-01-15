#include "SDL3/SDL_events.h"
#include "SDL3/SDL_keyboard.h"
#include "engine_core/inputs/input_registry.hpp"

using namespace effect::engine;

bool InputRegistry::check_action(Action action) const {
    return m_actions[static_cast<uint32_t>(action)];
}

void InputRegistry::process_event(const SDL_Event& event) {
    switch (event.type) {
    case SDL_EVENT_MOUSE_MOTION:
        m_mouse_state.xrel += event.motion.xrel;
        m_mouse_state.yrel += event.motion.yrel;
        break;
    }
}

void InputRegistry::process_keyboard_state() {
    auto* keyboard_state = SDL_GetKeyboardState(nullptr);
    // Will somehow need to interate over custom user binds in the future
    // Not sure if I need to pay attention to the length, surely its the size of
    // the number of scancodes SDL has?
    m_actions[static_cast<uint32_t>(Action::eCameraForward)] =
        keyboard_state[bindings.cam_forward_bind];
    m_actions[static_cast<uint32_t>(Action::eCameraBackward)] =
        keyboard_state[bindings.cam_backward_bind];
    m_actions[static_cast<uint32_t>(Action::eCameraRight)] =
        keyboard_state[bindings.cam_right_bind];
    m_actions[static_cast<uint32_t>(Action::eCameraLeft)] =
        keyboard_state[bindings.cam_left_bind];
}

void InputRegistry::refresh() {
    m_mouse_state.xrel = 0.0;
    m_mouse_state.yrel = 0.0;
}
