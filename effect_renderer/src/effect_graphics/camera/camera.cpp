#include "effect_graphics/camera/camera.hpp"
#include "effect_renderer/common.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include <algorithm>
#include <cstdint>

using namespace effect::renderer;

void Camera2D::rebuild(uint32_t window_width, uint32_t window_height) {
    projection = rebuild_projection({.cam_type = cam_type,
                                     .window_width = window_width,
                                     .window_height = window_height,
                                     .fovy = fovy,
                                     .base_width = base_width,
                                     .base_height = base_height,
                                     .scale_factor = scale_factor});
}
