#ifndef EFFECT_VULKAN_SCENE_NODE_H
#define EFFECT_VULKAN_SCENE_NODE_H

#include "effect_vulkan/common.h"
#include "glm/ext/matrix_float4x4.hpp"

namespace effect::api::vulkan {
struct SceneNode {
    NodeID id{};
    MeshID mesh{};
    MaterialID material{};
    glm::mat4 transform{};
};
} // namespace effect::api::vulkan

#endif
