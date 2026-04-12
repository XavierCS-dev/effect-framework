#include "effect_common/debug/debug.hpp"
#include "effect_renderer/common.h"
#include "effect_renderer/primitives/model_data.hpp"
#include "effect_renderer/primitives/vertex.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/buffers/buffer_allocator.hpp"
#include "effect_vulkan/queue/queue.hpp"
#include "effect_vulkan/rendering/material.hpp"
#include "effect_vulkan/rendering/mesh.hpp"
#include "effect_vulkan/texture/sampler.hpp"
#include "effect_vulkan/transfer/data_writer.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "effect_vulkan/util/util.hpp"
#include <effect_common/gen_vec/gen_vec.hpp>
#include <format>
#include <vector>

using namespace effect::renderer::vulkan;

void effect::renderer::SceneData::insert_mesh(
    const Device& device, const Queue& queue, DataWriter& data_writer,
    const renderer::CombinedMesh& model_mesh, EfeMeshID mesh_id) {
    auto vertices = std::vector<renderer::Vertex>{};
    auto indices = std::vector<renderer::Index>{};
    for (auto& primitive : model_mesh.primitives) {
        indices.append_range(primitive.indices);
        for (auto& vertex : primitive.vertices) {
            vertices.emplace_back(vertex.position, vertex.uv);
        }
    }
    auto vertex_block = data_writer.write_data<renderer::Vertex>(
        device, queue, vertices, m_vertex_buffer.unmanaged(),
        m_vertex_buffer.allocator());
    auto index_block = data_writer.write_data<renderer::Index>(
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

    m_meshes.insert({mesh_id, mesh});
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

const Mesh& effect::renderer::SceneData::get_mesh(EfeMeshID id) {
#ifndef NDEBUG
    effect::verify(m_meshes.contains(id), std::source_location::current(),
                   std::format("Invalid mesh id: {}", id));
#endif
    return m_meshes[id];
}

const Material& effect::renderer::SceneData::get_material(EfeMaterialID id) {
#ifndef NDEBUG
    effect::verify(m_materials.contains(id), std::source_location::current(),
                   std::format("Invalid material id: {} gen: {}", id.index,
                               id.generation));
#endif

    return m_materials.get(id).value();
}

void effect::renderer::SceneData::remove_mesh(EfeMeshID id) {
    auto mesh = m_meshes.at(id);
    m_meshes.erase(id);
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

void effect::renderer::SceneData::resize_target_image(
    const vulkan::Device& device, uint32_t width, uint32_t height) {
    m_target_image.resize(device, width, height);
}
