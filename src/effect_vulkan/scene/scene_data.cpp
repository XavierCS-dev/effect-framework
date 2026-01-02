#include "effect/common.h"
#include "effect/debug/logger.h"
#include "effect/primitives/instance_data.h"
#include "effect/primitives/model_data.h"
#include "effect/primitives/vertex.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/rendering/material.h"
#include "effect_vulkan/rendering/mesh.h"
#include "effect_vulkan/scene/scene_data.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <format>
#include <span>
#include <vector>

using namespace effect::api::vulkan;

effect::MeshID SceneData::insert_mesh(const Device& device, const Queue& queue,
                                      DataWriter& data_writer,
                                      const ModelMesh& model_mesh) {
    auto mesh = Mesh{};
    auto vertices = std::vector<Vertex>{};
    auto vertex_offset = vertex_buffer.end();
    auto index_offset = index_buffer.end();
    auto indices = std::vector<uint32_t>{};
    for (auto& primitive : model_mesh.primitives) {
        auto surface = MeshSurface{};
        if (!primitive.material_id) {
            effect::log_err("TODO: create a default material",
                            std::source_location::current(), true);
        }
        if (!materials.contains(*primitive.material_id)) {
            effect::log_err(
                std::format("Invalid material ID provided! Idx: {} Gen: {}",
                            primitive.material_id->index,
                            primitive.material_id->generation),
                std::source_location::current(), true);
        }
        surface.material = *primitive.material_id;
        surface.vertex_offset = vertex_offset;
        surface.index_offset = index_offset;
        surface.index_count = primitive.indices.size();
        indices.append_range(primitive.indices);
        for (auto& vertex : primitive.vertices) {
            vertices.emplace_back(vertex.position, vertex.uv);
        }
        mesh.surfaces.emplace_back(surface);
        vertex_offset += primitive.vertices.size();
        index_offset += primitive.indices.size();
    }
    mesh.vertex_count = vertices.size();
    mesh.vertex_offset = vertex_buffer.end();
    data_writer.write_data<Vertex>(device, queue, vertices, vertex_buffer,
                                   vertex_buffer.end());
    data_writer.write_data<uint32_t>(device, queue, indices, index_buffer,
                                     index_buffer.end());
    return meshes.insert(mesh);
}

effect::MaterialID SceneData::insert_material(ModelMaterial model_material) {
    if (!model_material.texture_id) {
        effect::log_err(std::format("Missing texture id for material {}",
                                    model_material.name),
                        std::source_location::current(), true);
    }
    if (!model_material.sampler_id) {
        effect::log_err(std::format("Missing sampler id for material {}",
                                    model_material.name),
                        std::source_location::current(), true);
    }
    if (!textures.contains_sampler(*model_material.sampler_id)) {
        effect::log_err(
            std::format("Invalid sampler id for material {}, Gen: {} Index: {}",
                        model_material.name,
                        model_material.sampler_id->generation,
                        model_material.sampler_id->index),
            std::source_location::current(), true);
    }
    if (!textures.contains_texture(*model_material.sampler_id)) {
        effect::log_err(
            std::format("Invalid texture id for material {}, Gen: {} Index: {}",
                        model_material.name,
                        model_material.texture_id->generation,
                        model_material.texture_id->index),
            std::source_location::current(), true);
    }

    Material material{};
    material.sampler = *model_material.sampler_id;
    material.texture = *model_material.texture_id;
    return materials.insert(material);
}
