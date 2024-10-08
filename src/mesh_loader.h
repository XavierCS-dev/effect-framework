#ifndef EFFECT_MESH_LOADER_H
#define EFFECT_MESH_LOADER_H

#include "engine.h"
#include "mesh.h"
#include <cstdint>
#include <deque>
#include <memory>
#include <string>

namespace effect {

struct MeshSurface {
    uint32_t start_index;
    uint32_t count;
};

struct MeshAsset {
    std::string name{};
    std::vector<MeshSurface> surfaces{};
    GPUMeshBuffers mesh_buffers{};
};

struct MeshAssetDescriptor {
    std::string path{};

    MeshAssetDescriptor &set_path(std::string path);
};

// Figure out when / how to upload meshes without passing a fuggin engine point
class MeshLoader {
  private:
    std::deque<MeshAssetDescriptor> mesh_descriptors{};

  public:
    void add_mesh(MeshAssetDescriptor mesh_descriptor);
    /// Load all added meshes
    /*
    std::vector<std::vector<std::shared_ptr<MeshAsset>>>
    load_meshes(Engine2D *engine);
    */
    /// Load the first mesh added and remove it from the dequeue
    std::vector<std::shared_ptr<MeshAsset>> load_first(Engine2D *engine);
};

} // namespace effect

#endif
