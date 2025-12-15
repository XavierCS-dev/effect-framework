#include "effect/debug/logger.h"
#include "effect/gltf/gltf_loader.h"
#include "effect/primitives/vertex.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/renderer/material.h"
#include "effect_vulkan/rendering/mesh.h"
#include "effect_vulkan/scene/scene.h"
#include "effect_vulkan/scene/scene_node.h"
#include "effect_vulkan/texture/sampler.h"
#include "effect_vulkan/texture/texture_pool.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <expected>
#include <fastgltf/types.hpp>
#include <format>
#include <vector>
#include <vulkan/vulkan_enums.hpp>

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

    // Separate local variable offsets needed in case something goes wrong, and
    // so the original offsets can be used to write the data in one operation
    // for each buffer
    auto index_offset = m_index_offset;
    auto vertex_offset = m_vertex_offset;
    std::vector<uint32_t> indices{};
    std::vector<Vertex> vertices{};
    for (auto& gltf_primitive : gltf_mesh.primitives) {
        auto scene_primitive = MeshSurface{};
        scene_primitive.index_count = gltf_primitive.indices.size();
        scene_primitive.index_offset = index_offset;
        scene_primitive.vertex_offset = vertex_offset;
        indices.append_range(gltf_primitive.indices);
        index_offset += scene_primitive.index_count;
        for (auto& gltf_vertex : gltf_primitive.vertices) {
            vertices.emplace_back(gltf_vertex.position, gltf_vertex.uv);
        }
        vertex_offset += gltf_primitive.vertices.size();

        // load material
        if (!gltf_primitive.material_index) {
            // Load default material later
            effect::log_err(
                std::format(
                    "GLTF primitive in node with index {} missing material",
                    node_index),
                std::source_location::current(), true);
        }
        auto scene_material = Material{};
        auto& gltf_material =
            loader.materials[gltf_primitive.material_index.value()];
        if (!gltf_material.texture_index) {
            // Add default texture later (image + sampler)
            effect::log_err(std::format("GLTF material required by node with "
                                        "index {} missing texture",
                                        node_index),
                            std::source_location::current(), true);
        }
        auto& gltf_texture =
            loader.textures[gltf_material.texture_index.value()];
        if (!gltf_texture.image_index) {
            // Add default image later
            effect::log_err(std::format("GLTF texture required by node with "
                                        "index {} missing image",
                                        node_index),
                            std::source_location::current(), true);
        }
        auto gltf_image = loader.images[gltf_texture.image_index.value()];
        if (!gltf_texture.sampler_index) {
            // Add default sampelr later
            effect::log_err(std::format("GLTF texture required by node with "
                                        "index {} missing sampler",
                                        node_index),
                            std::source_location::current(), true);
        }
        auto gltf_sampler = loader.samplers[gltf_texture.sampler_index.value()];
        // create sampler..somehow..a sampler builder would be useful!
        // Create texture...a bit harder.

        vk::Filter min_filter;
        vk::Filter mag_filter;
        switch (gltf_sampler.min_filter) {
        case fastgltf::Filter::Linear:
            min_filter = vk::Filter::eLinear;
            break;
        case fastgltf::Filter::Nearest:
            min_filter = vk::Filter::eNearest;
            break;
        default:
            effect::log_err("Mipmaps not supported",
                            std::source_location::current(), true);
            break;
        }
        switch (gltf_sampler.mag_filter) {
        case fastgltf::Filter::Linear:
            mag_filter = vk::Filter::eLinear;
            break;
        case fastgltf::Filter::Nearest:
            mag_filter = vk::Filter::eNearest;
            break;
        default:
            effect::log_err("Mipmaps not supported",
                            std::source_location::current(), true);
            break;
        }
        auto sampler_id = m_texture_pool.create_sampler(
            device, SamplerInfo{min_filter, mag_filter});
        scene_material.sampler = sampler_id;
        auto texture_id = m_texture_pool.create_texture(device, queue, writer,
                                                        gltf_image, sampler_id);
        scene_material.texture = texture_id;
        auto material_id = m_materials.insert(scene_material);
        scene_primitive.material = material_id;
        scene_mesh.surfaces.push_back(scene_primitive);
    }

    writer.write_data<Vertex>(device, queue, vertices, m_vertex_buffer,
                              m_vertex_offset);
    writer.write_data<uint32_t>(device, queue, indices, m_index_buffer,
                                m_index_offset);
    scene_mesh.vertex_count = vertices.size();
    m_vertex_offset = vertex_offset;
    m_index_offset = index_offset;

    auto mesh_id = m_meshes.insert(scene_mesh);
    scene_node.mesh = mesh_id;
    return m_nodes.insert(scene_node);
}
