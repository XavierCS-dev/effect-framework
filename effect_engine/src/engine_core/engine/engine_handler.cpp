#include "engine_core/engine/engine_handler.hpp"
#include <print>

using namespace effect::engine;

extern "C" {

void EfeEngineSetCameraSpeed(EfeEngineHandle* engine_handle, float speed) {
    engine_handle->engine.set_camera_speed(speed);
}
}
