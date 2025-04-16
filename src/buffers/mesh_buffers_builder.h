#ifndef MESH_BUFFERS_BUILDER_H
#define MESH_BUFFERS_BUILDER_H

#include "mesh_buffers.h"
#include "util_macros.h"
#include "vertex.h"
#include "vma.h"
#include "vulkan_handles.h"
#include <span>

namespace effect {

class MeshBuffersBuilder {
  public:
    SETTER(std::span<Vertex>, vertices, vertices)
    SETTER(std::span<uint32_t>, indices, indices)

    std::span<Vertex> vertices{};
    std::span<uint32_t> indices{};

    MeshBuffers build(VulkanHandles& handles, VmaAllocator allocator);
};

} // namespace effect

#endif
