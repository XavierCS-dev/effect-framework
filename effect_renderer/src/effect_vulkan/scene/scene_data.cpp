#include "effect_renderer/common.h"
#include "effect_renderer/primitives/model_data.hpp"
#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_renderer/primitives/vertex.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/buffers/buffer_allocator.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/rendering/material.h"
#include "effect_vulkan/rendering/mesh.h"
#include "effect_vulkan/rendering/render_instance.h"
#include "effect_vulkan/texture/sampler.h"
#include "effect_vulkan/transfer/data_writer.h"
#include "effect_vulkan/transfer/transfer_queue.h"
#include "effect_vulkan/util/util.h"
#include <effect_common/gen_vec/gen_vec.hpp>
#include <format>
#include <vector>

using namespace effect::api::vulkan;

EfeMeshID effect::renderer::SceneData::insert_mesh(
    const Device& device, const Queue& queue, DataWriter& data_writer,
    const renderer::CombinedMesh& model_mesh) {
    auto vertices = std::vector<renderer::Vertex>{};
    auto indices = std::vector<uint32_t>{};
    for (auto& primitive : model_mesh.primitives) {
        indices.append_range(primitive.indices);
        for (auto& vertex : primitive.vertices) {
            vertices.emplace_back(vertex.position, vertex.uv);
        }
    }
    auto vertex_block = data_writer.write_data<renderer::Vertex>(
        device, queue, vertices, m_vertex_buffer.unmanaged(),
        m_vertex_buffer.allocator());
    auto index_block = data_writer.write_data<uint32_t>(
        device, queue, indices, m_index_buffer.unmanaged(),
        m_index_buffer.allocator());
    auto mesh = Mesh{};
    mesh.vertex_memory_info = vertex_block;
    mesh.index_memory_info = index_block;
    mesh.vertex_offset = mesh.vertex_memory_info.offset;
    mesh.vertex_count = vertices.size();
    auto vertex_offset = mesh.vertex_memory_info.offset;
    auto index_offset = mesh.index_memory_info.offset;
    for (auto& primitive : model_mesh.primitives) {
        auto surface = MeshSurface{};
        if (!m_materials.contains(primitive.material)) {
            effect::log_err(
                std::format("Invalid material ID provided! Idx: {} Gen: {}",
                            primitive.material.index,
                            primitive.material.generation),
                std::source_location::current(), true);
        }
        surface.material = primitive.material;
        surface.vertex_offset = vertex_offset;
        surface.index_offset = index_offset;
        surface.index_count = primitive.indices.size();
        mesh.surfaces.push_back(surface);
        vertex_offset += primitive.vertices.size();
        index_offset += primitive.indices.size();
    }

    return m_meshes.insert(mesh);
}

EfeMaterialID effect::renderer::SceneData::insert_material(
    const effect::renderer::CombinedMaterial& model_material) {
    if (!m_textures.contains_sampler(model_material.sampler)) {
        effect::log_err(
            std::format("Invalid sampler id for material {}, Gen: {} Index: {}",
                        model_material.name, model_material.sampler.generation,
                        model_material.sampler.index),
            std::source_location::current(), true);
    }
    if (!m_textures.contains_texture(model_material.texture)) {
        effect::log_err(
            std::format("Invalid texture id for material {}, Gen: {} Index: {}",
                        model_material.name, model_material.texture.generation,
                        model_material.texture.index),
            std::source_location::current(), true);
    }

    Material material{};
    material.sampler = model_material.sampler;
    material.texture = model_material.texture;
    return m_materials.insert(material);
}

EfeTextureID effect::renderer::SceneData::insert_texture(
    const Device& device, const Queue& queue, DataWriter& writer,
    const renderer::CombinedImage& image, EfeSamplerID sampler) {
    return m_textures.create_texture(device, queue, writer, image.data,
                                     sampler);
}

EfeSamplerID
effect::renderer::SceneData::insert_sampler(const Device& device,
                                            renderer::CombinedSampler sampler) {
    auto sampler_info = SamplerInfo{};
    sampler_info.min_filter = get_filter(sampler.min_filter);
    sampler_info.mag_filter = get_filter(sampler.mag_filter);
    sampler_info.mip_filter = get_sampler_filter(sampler.mip_filter);
    return m_textures.create_sampler(device, sampler_info);
}

EfeRenderInstanceBlockID effect::renderer::SceneData::insert_instances(
    const Device& device, const Queue& queue, DataWriter& writer,
    std::span<renderer::RenderInstanceData> instance_data, EfeMeshID mesh,
    uint32_t current_frame) {
    if (!m_meshes.contains(mesh)) {
        effect::log_err(std::format("Invalid mesh: Gen: {}, idx: {}",
                                    mesh.generation, mesh.index),
                        std::source_location::current(), true);
    }

    auto& instance_buffer = m_frame_data[current_frame].instance_buffer;
    auto& instance_offset = m_frame_data[current_frame].instance_offset;
    auto instance_block = RenderInstanceBlock{};
    writer.write_unmanaged(device, queue, instance_data, instance_buffer,
                           instance_offset);
    instance_block.mesh = mesh;
    instance_block.count = instance_data.size();
    instance_block.first_instance = instance_offset;
    instance_offset += instance_data.size();
    return m_instances.insert(instance_block);
}

void effect::renderer::SceneData::update_instances(
    const Device& device, const Queue& queue, DataWriter& data_writer,
    EfeRenderInstanceBlockID id, std::span<renderer::RenderInstanceData> data,
    uint64_t current_frame) {
    // Rewrite all of this
    auto render_instance_block_res = m_instances.get(id);
    if (!render_instance_block_res) {
        effect::log_err(
            std::format(
                "Attempted to update invalid instance block: gen: {}, id: {}",
                id.generation, id.index),
            std::source_location::current(), true);
    }

    auto& render_instance_block = render_instance_block_res.value().get();
    auto& frame = m_frame_data[current_frame];
    auto& instance_offset = frame.instance_offset;
    data_writer.write_unmanaged(device, queue, data, frame.instance_buffer,
                                instance_offset);
    render_instance_block.first_instance = instance_offset;
    render_instance_block.count = data.size();
    instance_offset += data.size();
}

void effect::renderer::SceneData::update_uniforms(
    const Device& device, TransferQueue* queue,
    [[maybe_unused]] DataWriter& data_writer, const renderer::UniformData& data,
    uint64_t current_frame) {
    auto& frame = m_frame_data[current_frame];
    frame.uniform_array[0] = data;
    queue->transfer_copy_less<renderer::UniformData>(
        device, frame.uniform_array, frame.uniform_data, 0);
}

void effect::renderer::SceneData::remove_mesh(EfeMeshID id) {
    auto mesh = m_meshes.pop(id).value();
    m_vertex_buffer.allocator().free_block(mesh.vertex_memory_info);
    m_index_buffer.allocator().free_block(mesh.index_memory_info);
}

void effect::renderer::SceneData::remove_material(EfeMaterialID id) {
    m_materials.pop(id);
}

void effect::renderer::SceneData::remove_sampler(const Device& device,
                                                 EfeSamplerID sampler) {
    m_textures.remove_sampler(device, sampler);
}
void effect::renderer::SceneData::remove_texture(const Device& device,
                                                 EfeTextureID texture) {
    m_textures.remove_texture(device, texture);
}

void effect::renderer::SceneData::remove_instance_block(
    EfeRenderInstanceBlockID id) {
    auto _ = m_instances.pop(id).value();
}

void effect::renderer::SceneData::resize_target_image(
    const api::vulkan::Device& device, uint32_t width, uint32_t height) {
    m_target_image.resize(device, width, height);
}

uint64_t effect::renderer::SceneData::instance_buffer_size(uint64_t frame) {
    return m_frame_data[frame].instance_buffer.allocation_size();
}

void effect::renderer::SceneData::reset_instance_offset(uint64_t frame) {
    m_frame_data[frame].instance_offset = 0;
}

UnmanagedBuffer<effect::renderer::UniformData>&
effect::renderer::SceneData::uniform_buffer(uint64_t frame) {
    return m_frame_data[frame].uniform_data;
}
