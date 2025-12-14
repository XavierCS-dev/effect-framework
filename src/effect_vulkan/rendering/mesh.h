#ifndef EFFECT_VULKAN_MESH_H
#define EFFECT_VULKAN_MESH_H

#include "effect_vulkan/common.h"
#include <cstdint>
#include <string>
#include <vector>
#include <vulkan/vulkan.hpp>
namespace effect::api::vulkan {

struct MeshSurface {
    uint32_t index_offset;
    uint32_t index_count;
    uint32_t vertex_offset;
    MaterialID material;
};

// Actual vertex and index buffer is per scene
struct Mesh {
    uint32_t vertex_offset{};
    uint32_t vertex_count{};
    std::vector<MeshSurface> surfaces{};
};

} // namespace effect::api::vulkan

#endif
