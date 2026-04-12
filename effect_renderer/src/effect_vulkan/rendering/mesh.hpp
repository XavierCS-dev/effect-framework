#ifndef EFFECT_VULKAN_MESH_HPP
#define EFFECT_VULKAN_MESH_HPP

#include "effect_renderer/common.h"
#include "effect_vulkan/buffers/buffer_allocator.hpp"
#include <cstdint>
#include <vector>
#include <vulkan/vulkan.hpp>
namespace effect::renderer::vulkan {

struct MeshSurface {
    uint32_t index_offset;
    uint32_t index_count;
    uint32_t vertex_offset;
    EfeMaterialID material;
};

// Actual vertex and index buffer is per scene
struct Mesh {
    uint32_t vertex_offset{};
    uint32_t vertex_count{};
    std::vector<MeshSurface> surfaces{};
    MemoryBlock vertex_memory_info{};
    MemoryBlock index_memory_info{};
};

} // namespace effect::renderer::vulkan

#endif
