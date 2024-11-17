#ifndef EFFECT_MESH_MESH_LOADER_H
#define EFFECT_MESH_MESH_LOADER_H

#include "effect_debug.h"
#include "immediate_submit.h"
#include "mesh.h"
#include "vertex.h"
#include "vulkan_handles.h"
#include <cstdint>
#include <filesystem>
#include <span>

namespace effect {
class MeshLoader {
  public:
    MeshLoader() {}

    /// Create a mesh object from a local file
    std::expected<Mesh, EffectError> import_mesh(std::filesystem::path path);

    /// Upload a mesh to the GPU
    EffectError upload_mesh(const Mesh &mesh, VulkanHandles &handles,
                            ImmediateSubmit &immediate_submit);
};
} // namespace effect

#endif
