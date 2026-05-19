#include "effect_graphics/camera/camera.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"

using namespace effect::renderer;

Camera2D Camera2D::build(const Camera2DDesc& desc) {
    Camera2D camera = {.projection = rebuild_projection(desc),
                       .view = glm::identity<glm::mat4>(),
                       .cam_type = desc.cam_type,
                       .fovy = desc.fovy,
                       .base_width = desc.base_width,
                       .base_height = desc.base_height,
                       .scale_factor = desc.scale_factor};
    return camera;
}
