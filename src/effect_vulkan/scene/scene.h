#ifndef EFFECT_VULKAN_SCENE_H
#define EFFECT_VULKAN_SCENE_H

/*
Several points to consider if using a global vertex and index buffer for a full
scene.
- If a mesh is removed, all indices are invalidated!
- If the index buffer has a group of indices removed, all meshes are
invalidated!
*/

#include "effect/gltf/gltf_loader.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include "effect_vulkan/renderer/material.h"
#include "effect_vulkan/rendering/mesh.h"
#include "effect_vulkan/scene/scene_node.h"
#include "effect_vulkan/texture/texture_pool.h"
#include "effect_vulkan/transfer/data_writer.h"
#include "glm/ext/matrix_float4x4.hpp"
#include <expected>
#include <span>
#include <utility>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

// Think I will refactor this into a scene and scene manager
// Will need to be some translation from engine IDs to renderer scene IDs
class Scene {
  public:
    // Queue is temporary! Eventually DataWriter will have its own queue
    std::expected<NodeID, std::string> node_from_gltf(const Device& device,
                                                      DataWriter& writer,
                                                      const GLTFLoader& loader,
                                                      const Queue& queue,
                                                      uint32_t node_index);

    static std::expected<Scene, std::string> from_gltf(const Device& device,
                                                       DataWriter& writer,
                                                       const GLTFLoader& loader,
                                                       const Queue& queue);

    // add load node from node...an extra instance!.. instancing will be figured
    // out a bit later on
    void update_nodes(std::span<SceneNode> nodes);
    void update_nodes(SceneNode node);
    void delete_nodes(std::span<NodeID> ids);
    void delete_nodes(NodeID id);
    MeshID create_mesh();
    void delete_mesh(MeshID id);
    MaterialID create_material();
    void update_materials(std::span<Material> materials);
    void update_materials(Material material);
    void delete_material(MaterialID id);

  private:
    GenVec<SceneNode> m_nodes{};
    GenVec<Mesh> m_meshes{};
    GenVec<Material> m_materials{};
    // just one pipeline for now!
    // post processing pipeline will be separate from scene
    Pipeline m_pipeline;
    TexturePool m_texture_pool;
    Buffer m_vertex_buffer;
    Buffer m_index_buffer;
    uint32_t m_vertex_offset{};
    uint32_t m_index_offset{};
};

} // namespace effect::api::vulkan

#endif
