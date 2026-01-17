#include "engine_core/engine/engine_handler.hpp"

using namespace effect::engine;

extern "C" {

void EfeSetCameraSpeed(EfeEngineHandle* engine_handle, float speed) {
    engine_handle->engine.set_camera_speed(speed);
}
}
