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
    if (node_index >= loader.nodes.size()) {
        return std::unexpected{
            std::format("Invalid GLTF node index {}!", node_index)};
    }
    auto& node = loader.nodes[node_index];
    if (!node.mesh_index.has_value()) {
        return std::unexpected(
            std::format("GLTFNode node {} does not have a mesh!", node_index));
    }
    auto scene_node = SceneNode{};
    scene_node.transform = node.transform;
    const auto& mesh = loader.meshes[node.mesh_index.value()];

    auto scene_mesh = Mesh{};
    std::vector<Vertex> vertices{};
    std::vector<uint32_t> indices{};

    // In case something fails
    auto temp_index_offset = m_index_offset;
    for (auto& primitive : mesh.primitives) {
        auto surface = MeshSurface{};
        surface.index_count = primitive.indices.size();
        for (auto& vertex : primitive.vertices) {
            vertices.emplace_back(vertex.position, vertex.uv);
        }
        if (!primitive.material_index.has_value()) {
            // Later assign default material.
            effect::log_err(
                "Attempted to load GLTF primtive without a material!",
                std::source_location::current(), true);
        } else {
            surface.material = primitive.material_index.value();
            // load material data
        }
        surface.index_offset = temp_index_offset;
        indices.insert(indices.end(), primitive.indices.begin(),
                       primitive.indices.end());
        temp_index_offset += primitive.indices.size();
        scene_mesh.surfaces.push_back(surface);
    }
    scene_mesh.vertex_count = vertices.size();
    scene_mesh.vertex_offset = m_vertex_offset;

    writer.write_data<Vertex>(device, vertices, m_vertices, queue);
    writer.write_data<uint32_t>(device, indices, m_vertices, queue);
    m_index_offset += indices.size();
    m_vertex_offset += scene_mesh.vertex_count;

    // load each of the textures pointed to in primitive material
    // load the rest of the material
    // give material id to each of the primitives (MeshSurface)
    //  store the primitives in the scene mesh
    // give the scene mesh an id and give it to the node
}
