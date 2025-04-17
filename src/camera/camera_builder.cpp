#include "camera_builder.h"
#include "camera.h"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/trigonometric.hpp"

using namespace effect;

Camera CameraBuilder::build() {
    auto aspect_ratio = static_cast<float>(window_dimensions.width) /
                        static_cast<float>(window_dimensions.height);
    return Camera{
        glm::perspective(glm::radians(70.0f), aspect_ratio, 10000.0f, 0.1f),
        glm::translate(glm::identity<glm::mat4x4>(), glm::vec3{0.0, 0.0, 2.5}),
        aspect_ratio};
}
