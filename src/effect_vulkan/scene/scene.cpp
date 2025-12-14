#include "effect/debug/logger.h"
#include "effect/gltf/gltf_loader.h"
#include "effect/primitives/vertex.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/rendering/mesh.h"
#include "effect_vulkan/scene/scene.h"
#include "effect_vulkan/scene/scene_node.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <expected>
#include <format>
#include <vector>

using namespace effect::api::vulkan;

std::expected<NodeID, std::string>
Scene::node_from_gltf(const Device& device, DataWriter& writer,
                      const GLTFLoader& loader, const Queue& queue,
                      uint32_t node_index) {
    // When loading a singular node, only load the data the node directly needs,
    // upload the data bottom up.
    // Consider what to do for missing materials etc.
    // Do not assume any of the data already exists in scene, start fresh

    if (node_index >= loader.nodes.size()) {
        return std::unexpected(
            std::format("Invalid node index: {}", node_index));
    }
    auto& gltf_node = loader.nodes[node_index];
    auto scene_node = SceneNode{};
    scene_node.transform = gltf_node.transform;

    if (!gltf_node.mesh_index) {
        return std::unexpected(
            std::format("Node: {} is missing a mesh ID", node_index));
    }
    auto& gltf_mesh = loader.meshes[gltf_node.mesh_index.value()];
    auto scene_mesh = Mesh{};
    scene_mesh.vertex_offset = m_vertex_offset;

    // primtives will need to be loaded individually..they also have their own
    // materials, probably can't just keep loading stuff now
    // PRIMITIVES: if they are missing a material or texture etc, use a default
    // on in the future

    auto index_offset = m_index_offset;
    auto vertex_offset = m_vertex_offset;
    std::vector<uint32_t> indices{};
    std::vector<Vertex> vertices{};
    for (auto& gltf_primitive : gltf_mesh.primitives) {
        auto scene_primitive = MeshSurface{};
        scene_primitive.index_count = gltf_primitive.indices.size();
        scene_primitive.index_offset = m_index_offset;
        scene_primitive.vertex_offset = m_vertex_offset;
        indices.append_range(gltf_primitive.indices);
        index_offset += scene_primitive.index_count;
        for (auto& gltf_vertex : gltf_primitive.vertices) {
            vertices.emplace_back(gltf_vertex.position, gltf_vertex.uv);
        }
        vertex_offset += gltf_primitive.vertices.size();

        // loader material
    }

    // Copy vertex and index data into buffers

    scene_mesh.vertex_count = vertices.size();
    m_vertex_offset = vertex_offset;
    m_index_offset = index_offset;
}
