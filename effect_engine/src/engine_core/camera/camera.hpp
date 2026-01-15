#ifndef EFFECT_ENGINE_CAMERA_HPP
#define EFFECT_ENGINE_CAMERA_HPP

#include "engine_core/inputs/input_registry.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include <cstdint>

namespace effect::engine {

struct Camera {
    float yaw;
    float pitch;
    float roll;
    glm::mat4 projection;
    glm::mat4 view;
    glm::vec3 eye;
    glm::vec3 forward;
    glm::vec3 up;
    float base_speed;
    float look_speed;
};

struct FlyCamera3D {
    static void move(const InputRegistry& inputs, Camera& camera,
                     uint64_t time_delta);
};

// Switch to C style function pointers
class CameraController {
  public:
    // use if inputs.camera_forward....etc or something?
    void move(const InputRegistry& inputs, Camera& camera, uint64_t time_delta);
    void update_move(void (*func)(const InputRegistry&, Camera&, uint64_t));

  private:
    void (*m_move)(const InputRegistry&, Camera&, uint64_t) = FlyCamera3D::move;
};

class FPSCamera3D {};

} // namespace effect::engine

#endif
