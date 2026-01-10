#ifndef EFFECT_VULKAN_MESH_H
#define EFFECT_VULKAN_MESH_H

#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer_allocator.h"
#include <cstdint>
#include <vector>
#include <vulkan/vulkan.hpp>
namespace effect::api::vulkan {

struct MeshSurface {
    uint32_t index_offset;
    uint32_t index_count;
    uint32_t vertex_offset;
    renderer::MaterialID material;
};

// Actual vertex and index buffer is per scene
struct Mesh {
    uint32_t vertex_offset{};
    uint32_t vertex_count{};
    std::vector<MeshSurface> surfaces{};
    MemoryBlock vertex_memory_info{};
    MemoryBlock index_memory_info{};
};

} // namespace effect::api::vulkan

#endif
