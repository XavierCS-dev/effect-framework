#include "effect_graphics/camera/camera.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"

using namespace effect::renderer;

Camera2D Camera2D::build([[maybe_unused]] const Camera2DDesc& desc) {

    return {.view = glm::identity<glm::mat4>()};
}
