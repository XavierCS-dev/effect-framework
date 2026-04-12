#ifndef EFFECT_VULKAN_RENDER_NODE_H
#define EFFECT_VULKAN_RENDER_NODE_H

#include "effect_renderer/common.h"
#include "glm/ext/matrix_float4x4.hpp"

namespace effect::api::vulkan {
struct RenderNode {
    EfeMeshID mesh{};
    glm::mat4 transform{};
};
} // namespace effect::api::vulkan

#endif
