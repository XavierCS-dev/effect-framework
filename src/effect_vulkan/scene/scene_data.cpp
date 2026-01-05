#include "effect/common.h"
#include "effect/debug/logger.h"
#include "effect/primitives/model_data.h"
#include "effect/primitives/render_instance_data.h"
#include "effect/primitives/vertex.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/rendering/material.h"
#include "effect_vulkan/rendering/mesh.h"
#include "effect_vulkan/rendering/render_instance.h"
#include "effect_vulkan/scene/scene_data.h"
#include "effect_vulkan/texture/sampler.h"
#include "effect_vulkan/transfer/data_writer.h"
#include "vulkan/vulkan.hpp"
#include <format>
#include <span>
#include <vector>

using namespace effect::api::vulkan;

effect::MeshID SceneData::insert_mesh(const Device& device, const Queue& queue,
                                      DataWriter& data_writer,
                                      const ModelMesh& model_mesh) {
    auto mesh = Mesh{};
    auto vertices = std::vector<Vertex>{};
    auto vertex_offset = vertex_buffer.size();
    auto index_offset = index_buffer.size();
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
    mesh.vertex_offset = vertex_buffer.size();
    data_writer.write_data<Vertex>(device, queue, vertices, vertex_buffer,
                                   vertex_buffer.end_bytes());
    data_writer.write_data<uint32_t>(device, queue, indices, index_buffer,
                                     index_buffer.end_bytes());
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

effect::TextureID SceneData::insert_texture(const Device& device,
                                            const Queue& queue,
                                            DataWriter& writer,
                                            const ModelImage& image,
                                            SamplerID sampler) {
    return textures.create_texture(device, queue, writer, image.data, sampler);
}

effect::SamplerID SceneData::insert_sampler(const Device& device,
                                            ModelSampler sampler) {
    auto sampler_info = SamplerInfo{};
    switch (sampler.min_filter) {
    case effect::ModelFilter::eLinear:
        sampler_info.min_filter = vk::Filter::eLinear;
        break;
    case effect::ModelFilter::eNearestMipMapNearest:
    case effect::ModelFilter::eNearestMipMapLinear:
    case effect::ModelFilter::eLinearMipMapNearest:
    case effect::ModelFilter::eLinearMipMapLinear:
    case effect::ModelFilter::eNearest:
        sampler_info.min_filter = vk::Filter::eNearest;
        break;
    default:
        effect::log_err(std::format("Unsupport min sampler type: {}",
                                    static_cast<uint32_t>(sampler.min_filter)),
                        std::source_location::current(), true);
    }
    switch (sampler.mag_filter) {
    case effect::ModelFilter::eLinear:
        sampler_info.mag_filter = vk::Filter::eLinear;
        break;
    case effect::ModelFilter::eNearestMipMapNearest:
    case effect::ModelFilter::eNearestMipMapLinear:
    case effect::ModelFilter::eLinearMipMapNearest:
    case effect::ModelFilter::eLinearMipMapLinear:
    case effect::ModelFilter::eNearest:
        sampler_info.mag_filter = vk::Filter::eNearest;
        break;
    default:
        effect::log_err(std::format("Unsupport mag sampler type: {}",
                                    static_cast<uint32_t>(sampler.mag_filter)),
                        std::source_location::current(), true);
    }
    return textures.create_sampler(device, sampler_info);
}

effect::RenderInstanceBlockID
SceneData::insert_instances(const Device& device, const Queue& queue,
                            DataWriter& writer,
                            std::span<RenderInstanceData> instance_data,
                            MeshID mesh, uint32_t current_frame) {
    if (!meshes.contains(mesh)) {
        effect::log_err(std::format("Invalid mesh: Gen: {}, idx: {}",
                                    mesh.generation, mesh.index),
                        std::source_location::current(), true);
    }
    auto instance_block = RenderInstanceBlock{};
    instance_block.mesh = mesh;
    instance_block.count = instance_data.size();
    auto& instance_buffer = frame_data[current_frame].instance_buffer;
    instance_block.instance_data_offset = instance_buffer.end_bytes();
    auto instance_data_offset = instance_buffer.end_bytes();
    auto staging_buffer_offset = frame_staging_buffer.end_bytes();
    writer.write_data(device, queue, instance_data, instance_buffer,
                      instance_data_offset);
    // Copy to staging buffer as well so the staging buffer is a source of
    // copies to the other buffers
    writer.write_data(device, queue, instance_data, frame_staging_buffer,
                      staging_buffer_offset);
    auto copy_region = vk::BufferCopy2{}
                           .setSrcOffset(instance_data_offset)
                           .setDstOffset(staging_buffer_offset)
                           .setSize(instance_data.size_bytes());
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        if (i == current_frame) {
            continue;
        }
        auto& frame = frame_data[i];
        frame.transfers.emplace_back(copy_region);
    }
    return instances.insert(instance_block);
}

void SceneData::flush_transfers(const Device& device, const Queue& queue,
                                DataWriter& data_writer, uint64_t frame_index) {
    auto& frame = frame_data[frame_index];

    for (auto& transfer : frame.transfers) {
        data_writer.copy_buffers(device, queue, frame_staging_buffer,
                                 frame.instance_buffer, transfer.buffer_copy);
    }

    frame.transfers.clear();
}
