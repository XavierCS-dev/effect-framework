#ifndef EFFECT_VULKAN_MESH_H
#define EFFECT_VULKAN_MESH_H

#include "effect_vulkan/common.h"
#include <cstdint>
#include <string>
#include <vector>
#include <vulkan/vulkan.hpp>
namespace effect::api::vulkan {

struct MeshSurface {
    uint32_t start_index;
    uint32_t index_count;
};

// Actual index buffer is per scene
struct Mesh {
    std::vector<MeshSurface> surfaces{};
};

} // namespace effect::api::vulkan

#endif
