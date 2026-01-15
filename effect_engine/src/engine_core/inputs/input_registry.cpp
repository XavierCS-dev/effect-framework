#include "SDL3/SDL_events.h"
#include "engine_core/inputs/input_registry.hpp"

using namespace effect::engine;

bool InputRegistry::check_action(Action action) const {
    return m_actions[static_cast<uint32_t>(action)];
}

void InputRegistry::process_event(const SDL_Event& event) {
    switch (event.type) {
    case SDL_EVENT_KEY_DOWN:
        // Will need to figure out a cleaner and faster way of doing this as the
        // number of bindings grow...
        if (event.key.key == bindings.cam_forward_bind)
            m_actions[static_cast<uint32_t>(Action::eCameraForward)] = true;
        if (event.key.key == bindings.cam_backward_bind)
            m_actions[static_cast<uint32_t>(Action::eCameraBackward)] = true;
        if (event.key.key == bindings.cam_right_bind)
            m_actions[static_cast<uint32_t>(Action::eCameraRight)] = true;
        if (event.key.key == bindings.cam_left_bind)
            m_actions[static_cast<uint32_t>(Action::eCameraLeft)] = true;
        break;
    case SDL_EVENT_KEY_UP:
        if (event.key.key == bindings.cam_forward_bind)
            m_actions[static_cast<uint32_t>(Action::eCameraForward)] = false;
        if (event.key.key == bindings.cam_backward_bind)
            m_actions[static_cast<uint32_t>(Action::eCameraBackward)] = false;
        if (event.key.key == bindings.cam_right_bind)
            m_actions[static_cast<uint32_t>(Action::eCameraRight)] = false;
        if (event.key.key == bindings.cam_left_bind)
            m_actions[static_cast<uint32_t>(Action::eCameraLeft)] = false;

        break;
    case SDL_EVENT_MOUSE_MOTION:
        m_mouse_state.xrel += event.motion.xrel;
        m_mouse_state.yrel += event.motion.yrel;
        break;
    }
}

void InputRegistry::refresh() {
    m_mouse_state.xrel = 0.0;
    m_mouse_state.yrel = 0.0;
}
