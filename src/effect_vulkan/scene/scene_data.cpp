#include "effect/common.h"
#include "effect/debug/logger.h"
#include "effect/primitives/model_data.h"
#include "effect/primitives/render_instance_data.h"
#include "effect/primitives/uniform_data.h"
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
#include <print>
#include <span>
#include <vector>

using namespace effect::api::vulkan;

effect::MeshID SceneData::insert_mesh(const Device& device, const Queue& queue,
                                      DataWriter& data_writer,
                                      const ModelMesh& model_mesh) {
    // Now..how to ger appropriate index and vertex offsets
    auto mesh = Mesh{};
    auto vertices = std::vector<Vertex>{};
    auto vertex_offset = vertex_buffer.end();
    auto index_offset = index_buffer.end();
    std::println("Vertex offset: {}, Index offset: {}", vertex_offset,
                 index_offset);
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
    std::println("Vertex Count: {}, Index Count: {}", vertices.size(),
                 indices.size());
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
    instance_block.size_bytes = instance_data.size_bytes();
    auto& instance_buffer = frame_data[current_frame].instance_buffer;
    instance_block.size = instance_data.size();
    instance_block.first_instance = instance_buffer.end();
    instance_block.byte_offset = instance_buffer.end_bytes();
    auto instance_data_byte_offset = instance_buffer.end_bytes();
    auto staging_buffer_byte_offset = frame_staging_buffer.end_bytes();
    writer.write_block(device, queue, instance_data, instance_buffer,
                       instance_block.count, instance_buffer.end());
    // Copy to staging buffer as well so the staging buffer is a source of
    // copies to the other buffers
    writer.write_bytes(device, queue, instance_data, frame_staging_buffer,
                       staging_buffer_byte_offset);
    auto copy_region = vk::BufferCopy2{}
                           .setSrcOffset(staging_buffer_byte_offset)
                           .setDstOffset(instance_data_byte_offset)
                           .setSize(instance_data.size_bytes());

    schedule_transfers(copy_region, instance_block.size_bytes, current_frame);

    return instances.insert(instance_block);
}

void SceneData::flush_transfers(const Device& device, const Queue& queue,
                                DataWriter& data_writer, uint64_t frame_index) {
    auto& frame = frame_data[frame_index];

    for (auto& transfer : frame.transfers) {
        data_writer.copy_buffers(device, queue, frame_staging_buffer,
                                 frame.instance_buffer, transfer.buffer_copy,
                                 transfer.block_size);
    }

    frame.transfers.clear();
}

void SceneData::update_instances(const Device& device, const Queue& queue,
                                 DataWriter& data_writer,
                                 RenderInstanceBlockID id,
                                 std::span<RenderInstanceData> data,
                                 uint64_t current_frame) {
    // Rewrite all of this
    auto render_instance_block_res = instances.get(id);
    if (!render_instance_block_res) {
        effect::log_err(
            std::format(
                "Attempted to update invalid instance block: gen: {}, id: {}",
                id.generation, id.index),
            std::source_location::current(), true);
    }
    auto& render_instance_block = render_instance_block_res.value().get();
    auto& frame = frame_data[current_frame];
    // This is the part where instance blocks have to be moved around if they
    // are too large. May actually be time to implement the buffer free ranges
    // now....
    render_instance_block.count = data.size();
    vk::BufferCopy2 buffer_copy{};
    if (data.size() <= render_instance_block.size) {
        data_writer.write_data(device, queue, data, frame.instance_buffer,
                               render_instance_block.first_instance);
    } else {
        render_instance_block.size_bytes = data.size_bytes() * 2;
        render_instance_block.size = data.size() * 2;
        render_instance_block.byte_offset = frame.instance_buffer.end_bytes();
        render_instance_block.first_instance = frame.instance_buffer.end();
        std::println("First instance: {}",
                     render_instance_block.first_instance);
        data_writer.write_block(device, queue, data, frame.instance_buffer,
                                render_instance_block.size,
                                render_instance_block.first_instance);
    }
    buffer_copy.setDstOffset(render_instance_block.byte_offset);
    buffer_copy.setSize(data.size_bytes())
        .setSrcOffset(frame_staging_buffer.end_bytes());
    data_writer.write_bytes(device, queue, data, frame_staging_buffer,
                            frame_staging_buffer.end_bytes());
    schedule_transfers(buffer_copy, render_instance_block.size_bytes,
                       current_frame);
    render_instance_block_res = instances.get(id);
    render_instance_block = render_instance_block_res.value().get();
}

void SceneData::schedule_transfers(vk::BufferCopy2 copy_region,
                                   size_t block_size_bytes,
                                   uint64_t current_frame) {
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        if (i == current_frame) {
            continue;
        }
        auto& frame = frame_data[i];
        frame.transfers.emplace_back(copy_region, block_size_bytes);
    }
}

void SceneData::update_uniforms(const Device& device, const Queue& queue,
                                DataWriter& data_writer,
                                const UniformData& data,
                                uint64_t current_frame) {
    auto& frame = frame_data[current_frame];
    std::array<UniformData, 1> uniform_data = {data};
    data_writer.write_data<UniformData>(device, queue, uniform_data,
                                        frame.uniform_data, 0);
    auto staging_offset = frame_staging_buffer.end_bytes();
    data_writer.write_bytes<UniformData, uint8_t>(
        device, queue, uniform_data, frame_staging_buffer,
        frame_staging_buffer.end_bytes());
    auto copy_region = vk::BufferCopy2{}
                           .setSize(sizeof(UniformData))
                           .setSrcOffset(0)
                           .setDstOffset(staging_offset);
    schedule_transfers(copy_region, sizeof(UniformData), current_frame);
}

void SceneData::remove_mesh(MeshID id) { meshes.pop(id).value(); }

void SceneData::remove_material(MaterialID id) { materials.pop(id); }

void SceneData::remove_sampler(const Device& device, SamplerID sampler) {
    textures.remove_sampler(device, sampler);
}
void SceneData::remove_texture(const Device& device, TextureID texture) {
    textures.remove_texture(device, texture);
}

void SceneData::remove_instance_block(RenderInstanceBlockID id) {
    instances.pop(id);
}
