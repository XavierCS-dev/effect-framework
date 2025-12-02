#ifndef EFFECT_VULKAN_SCENE_H
#define EFFECT_VULKAN_SCENE_H

/*
Several points to consider if using a global vertex and index buffer for a full
scene.
- If a mesh is removed, all indices are invalidated!
- If the index buffer has a group of indices removed, all meshes are
invalidated!
*/

#include "effect_vulkan/common.h"
#include "effect_vulkan/renderer/material.h"
#include "effect_vulkan/rendering/mesh.h"
#include "effect_vulkan/scene/scene_node.h"
#include "effect_vulkan/texture/texture_pool.h"
#include "glm/ext/matrix_float4x4.hpp"
#include <span>
#include <utility>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

struct FreeIDs {
    std::vector<NodeID> free_nodes{};
    std::vector<MeshID> free_meshes{};
    std::vector<MaterialID> free_materials{};
    std::vector<PipelineID> free_material_pipelines{};
    std::vector<SamplerID> free_samplers{};
};

class Scene {
  public:
    NodeID create_node(MeshID mesh_id, MaterialID material_id,
                       glm::mat4 transform);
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
    std::vector<SceneNode> m_nodes{};
    std::vector<Mesh> m_meshes{};
    std::vector<Material> m_material{};
    std::vector<MaterialPipeline> m_material_pipelines{};
    std::vector<vk::Sampler> m_samplers{};
    TexturePool m_texture_pool;
    vk::Buffer m_vertices{};
    vk::Buffer m_indices{};
    FreeIDs m_free_ids{};
};

} // namespace effect::api::vulkan

#endif
