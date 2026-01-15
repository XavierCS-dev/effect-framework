#ifndef EFFECT_ENGINE_CAMERA_MATHS_H
#define EFFECT_ENGINE_CAMERA_MATHS_H

#include <cstdint>
extern "C" {
void Efe_fps_camera_look(float out_eye[3], float out_forward[3],
                         float out_up[3], float xrel, float yrel, float speed);
}

#endif
