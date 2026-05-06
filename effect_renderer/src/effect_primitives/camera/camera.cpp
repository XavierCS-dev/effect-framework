#include "effect_renderer/primitives/camera.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include <cstdint>

using namespace effect::renderer;

void Camera::rebuild_projection(uint32_t window_width, uint32_t window_height) {
    float aspect_ratio = static_cast<float>(window_width) / window_height;
    switch (cam_type) {
    case CameraType::ePerspective:
        projection = glm::perspectiveLH(fovy, aspect_ratio, 10000.0f, 0.01f);
        break;
    case CameraType::eOrthographic:
        projection = glm::orthoLH<float>(-aspect_ratio, aspect_ratio, -1.0, 1.0,
                                         1000.0, 0.1);
        break;
    };
}
