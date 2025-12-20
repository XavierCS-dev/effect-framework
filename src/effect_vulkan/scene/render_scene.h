#ifndef EFFECT_VULKAN_RENDER_SCENE_H
#define EFFECT_VULKAN_RENDER_SCENE_H

/*
Several points to consider if using a global vertex and index buffer for a full
scene.
- If a mesh is removed, all indices are invalidated!
- If the index buffer has a group of indices removed, all meshes are
invalidated!
*/

#include "effect/gltf/gltf_loader.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/descriptors/descriptor_set.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include "effect_vulkan/renderer/material.h"
#include "effect_vulkan/rendering/mesh.h"
#include "effect_vulkan/scene/render_node.h"
#include "effect_vulkan/texture/texture_pool.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <expected>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

// Think I will refactor this into a scene and scene manager
// Will need to be some translation from engine IDs to renderer scene IDs
class RenderScene {
  public:
    RenderScene(DescriptorPool descriptor_pool, DescriptorSet descriptor_set,
                Pipeline pipeline, TexturePool texture_pool,
                Buffer vertex_buffer, Buffer index_buffer)
        : m_descriptor_pool{std::move(descriptor_pool)},
          m_descriptor_set{descriptor_set}, m_pipeline{std::move(pipeline)},
          m_texture_pool{std::move(texture_pool)},
          m_vertex_buffer{std::move(vertex_buffer)},
          m_index_buffer{std::move(index_buffer)} {}

    // Queue is temporary! Eventually DataWriter will have its own queue
    std::expected<NodeID, std::string> node_from_gltf(const Device& device,
                                                      DataWriter& writer,
                                                      const GLTFLoader& loader,
                                                      const Queue& queue,
                                                      uint32_t node_index);

  private:
    // Stores the global uniform data
    DescriptorPool m_descriptor_pool;
    DescriptorSet m_descriptor_set;
    // just one pipeline for now!
    // post processing pipeline will be separate from scene
    Pipeline m_pipeline;
    TexturePool m_texture_pool;
    Buffer m_vertex_buffer;
    Buffer m_index_buffer;
    GenVec<RenderNode> m_nodes{};
    GenVec<Mesh> m_meshes{};
    GenVec<Material> m_materials{};
    uint32_t m_vertex_offset{};
    uint32_t m_index_offset{};
};

} // namespace effect::api::vulkan

#endif
