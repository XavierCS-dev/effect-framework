#include "effect_graphics/camera/camera.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"

using namespace effect::renderer;

Camera Camera::build(const CameraDesc& desc) {
    float aspect_ratio =
        static_cast<float>(desc.window_width) / desc.window_height;
    Camera camera = {.projection = {},
                     .view = glm::identity<glm::mat4>(),
                     .cam_type = desc.cam_type,
                     .fovy = desc.fovy};
    switch (desc.cam_type) {
    case CameraType::ePerspective:
        camera.projection =
            glm::perspectiveLH(desc.fovy, aspect_ratio, 10000.0f, 0.01f);
        break;
    case CameraType::eOrthographic:
        camera.projection = glm::orthoLH<float>(
            0, static_cast<float>(desc.window_width) / 8.0, 0,
            static_cast<float>(desc.window_height) / 8.0, 1000.0, 0.01);
        break;
    };
    return camera;
}
