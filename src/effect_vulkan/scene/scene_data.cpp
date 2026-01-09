#include "effect_renderer/common.hpp"
#include "effect_renderer/primitives/model_data.hpp"
#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_renderer/primitives/vertex.hpp"
#include "effect_vulkan/buffers/buffer_allocator.h"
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
#include <vector>

using namespace effect::api::vulkan;

effect::renderer::MeshID
SceneData::insert_mesh(const Device& device, const Queue& queue,
                       DataWriter& data_writer,
                       const renderer::ModelMesh& model_mesh) {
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
    mesh.vertex_offset = mesh.vertex_memory_info.element_offset;
    mesh.vertex_count = vertices.size();
    auto vertex_offset = mesh.vertex_memory_info.element_offset;
    auto index_offset = mesh.index_memory_info.element_offset;
    for (auto& primitive : model_mesh.primitives) {
        auto surface = MeshSurface{};
        if (!primitive.material_id) {
            effect::log_err("TODO: create a default material",
                            std::source_location::current(), true);
        }
        if (!m_materials.contains(*primitive.material_id)) {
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
        mesh.surfaces.push_back(surface);
        vertex_offset += primitive.vertices.size();
        index_offset += primitive.indices.size();
    }

    return m_meshes.insert(mesh);
}

effect::renderer::MeshID
SceneData::insert_mesh(const Device& device, const Queue& queue,
                       DataWriter& data_writer,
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
    mesh.vertex_offset = mesh.vertex_memory_info.element_offset;
    mesh.vertex_count = vertices.size();
    auto vertex_offset = mesh.vertex_memory_info.element_offset;
    auto index_offset = mesh.index_memory_info.element_offset;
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

effect::renderer::MaterialID
SceneData::insert_material(effect::renderer::ModelMaterial model_material) {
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
    if (!m_textures.contains_sampler(*model_material.sampler_id)) {
        effect::log_err(
            std::format("Invalid sampler id for material {}, Gen: {} Index: {}",
                        model_material.name,
                        model_material.sampler_id->generation,
                        model_material.sampler_id->index),
            std::source_location::current(), true);
    }
    if (!m_textures.contains_texture(*model_material.sampler_id)) {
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
    return m_materials.insert(material);
}

effect::renderer::TextureID
SceneData::insert_texture(const Device& device, const Queue& queue,
                          DataWriter& writer, const renderer::ModelImage& image,
                          renderer::SamplerID sampler) {
    return m_textures.create_texture(device, queue, writer, image.data,
                                     sampler);
}

effect::renderer::SamplerID
SceneData::insert_sampler(const Device& device,
                          renderer::ModelSampler sampler) {
    auto sampler_info = SamplerInfo{};
    switch (sampler.min_filter) {
    case effect::renderer::ModelFilter::eLinear:
        sampler_info.min_filter = vk::Filter::eLinear;
        break;
    case effect::renderer::ModelFilter::eNearestMipMapNearest:
    case effect::renderer::ModelFilter::eNearestMipMapLinear:
    case effect::renderer::ModelFilter::eLinearMipMapNearest:
    case effect::renderer::ModelFilter::eLinearMipMapLinear:
    case effect::renderer::ModelFilter::eNearest:
        sampler_info.min_filter = vk::Filter::eNearest;
        break;
    default:
        effect::log_err(std::format("Unsupport min sampler type: {}",
                                    static_cast<uint32_t>(sampler.min_filter)),
                        std::source_location::current(), true);
    }
    switch (sampler.mag_filter) {
    case effect::renderer::ModelFilter::eLinear:
        sampler_info.mag_filter = vk::Filter::eLinear;
        break;
    case effect::renderer::ModelFilter::eNearestMipMapNearest:
    case effect::renderer::ModelFilter::eNearestMipMapLinear:
    case effect::renderer::ModelFilter::eLinearMipMapNearest:
    case effect::renderer::ModelFilter::eLinearMipMapLinear:
    case effect::renderer::ModelFilter::eNearest:
        sampler_info.mag_filter = vk::Filter::eNearest;
        break;
    default:
        effect::log_err(std::format("Unsupport mag sampler type: {}",
                                    static_cast<uint32_t>(sampler.mag_filter)),
                        std::source_location::current(), true);
    }
    return m_textures.create_sampler(device, sampler_info);
}

effect::renderer::RenderInstanceBlockID SceneData::insert_instances(
    const Device& device, const Queue& queue, DataWriter& writer,
    std::span<renderer::RenderInstanceData> instance_data,
    renderer::MeshID mesh, uint32_t current_frame) {
    if (!m_meshes.contains(mesh)) {
        effect::log_err(std::format("Invalid mesh: Gen: {}, idx: {}",
                                    mesh.generation, mesh.index),
                        std::source_location::current(), true);
    }

    auto& instance_buffer = m_frame_data[current_frame].instance_buffer;
    auto instance_block = RenderInstanceBlock{};
    instance_block.memory_info =
        writer.write_data(device, queue, instance_data, instance_buffer,
                          m_instance_buffer_allocator);
    instance_block.mesh = mesh;
    instance_block.count = instance_data.size();
    instance_block.first_instance = instance_block.memory_info.element_offset;
    auto instance_data_byte_offset = instance_block.memory_info.element_offset *
                                     sizeof(renderer::RenderInstanceData);
    // Copy to staging buffer as well so the staging buffer is a source of
    // copies to the other buffers
    // TODO: Check correctness of write bytes and what it returns
    auto staging_block = writer.write_bytes<renderer::RenderInstanceData>(
        device, queue, instance_data, m_frame_staging_buffer.unmanaged(),
        m_frame_staging_buffer.allocator());
    auto staging_buffer_byte_offset = staging_block.element_offset;
    auto copy_region = vk::BufferCopy2{}
                           .setSrcOffset(staging_buffer_byte_offset)
                           .setDstOffset(instance_data_byte_offset)
                           .setSize(instance_data.size_bytes());

    Transfer transfer{};
    transfer.copy_region = copy_region;
    transfer.block_byte_size = instance_data.size_bytes();
    transfer.instance_transfer = true;
    m_schedule_transfers(transfer, current_frame);

    return m_instances.insert(instance_block);
}

void SceneData::flush_transfers(const Device& device, const Queue& queue,
                                DataWriter& data_writer, uint64_t frame_index) {
    static_assert(FRAMES_IN_FLIGHT == 2,
                  "Transfer flushing made with only 2 FIF in mind, to make it "
                  "easier to track with done staging buffer memory ranges");
    auto& frame = m_frame_data[frame_index];

    for (auto& transfer : frame.transfers) {
        // Should be identical so already returned when instances updated or
        // inserted
        if (transfer.instance_transfer) {
            data_writer.copy_buffers(
                device, queue, m_frame_staging_buffer.unmanaged(),
                frame.instance_buffer, m_instance_buffer_allocator,
                transfer.copy_region, transfer.block_byte_size);
        } else {
            data_writer.copy_buffers(
                device, queue, m_frame_staging_buffer.unmanaged(),
                frame.uniform_data, m_uniform_buffer_allocator,
                transfer.copy_region, transfer.block_byte_size);
        }
        m_frame_staging_buffer.allocator().free_range(
            {transfer.copy_region.srcOffset, transfer.copy_region.size});
    }
    frame.transfers.clear();
}

void SceneData::m_schedule_transfers(Transfer transfer,
                                     uint64_t current_frame) {
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        if (i == current_frame) {
            continue;
        }
        auto& frame = m_frame_data[i];
        frame.transfers.push_back(transfer);
    }
}

void SceneData::update_instances(const Device& device, const Queue& queue,
                                 DataWriter& data_writer,
                                 renderer::RenderInstanceBlockID id,
                                 std::span<renderer::RenderInstanceData> data,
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
    // This is the part where instance blocks have to be moved around if they
    // are too large. May actually be time to implement the buffer free ranges
    // now....
    render_instance_block.count = data.size();
    vk::BufferCopy2 buffer_copy{};
    render_instance_block.memory_info = data_writer.write_data(
        device, queue, data, frame.instance_buffer, m_instance_buffer_allocator,
        render_instance_block.memory_info);
    render_instance_block.first_instance =
        render_instance_block.memory_info.element_offset;
    auto staging_block = data_writer.write_bytes(
        device, queue, data, m_frame_staging_buffer.unmanaged(),
        m_frame_staging_buffer.allocator());
    buffer_copy.setSrcOffset(staging_block.element_offset)
        .setDstOffset(render_instance_block.memory_info.element_offset *
                      sizeof(renderer::RenderInstanceData))
        .setSize(data.size_bytes());
    auto transfer = Transfer{};
    transfer.copy_region = buffer_copy;
    transfer.block_byte_size = render_instance_block.memory_info.element_count *
                               sizeof(renderer::RenderInstanceData);
    transfer.instance_transfer = true;
    m_schedule_transfers(transfer, current_frame);
}

void SceneData::update_uniforms(const Device& device, const Queue& queue,
                                DataWriter& data_writer,
                                const renderer::UniformData& data,
                                uint64_t current_frame) {
    auto& frame = m_frame_data[current_frame];
    std::array<renderer::UniformData, 1> uniform_data = {data};
    data_writer.write_unchecked<renderer::UniformData>(
        device, queue, uniform_data, frame.uniform_data, 0);

    auto staging_block = data_writer.write_bytes<renderer::UniformData>(
        device, queue, uniform_data, m_frame_staging_buffer.unmanaged(),
        m_frame_staging_buffer.allocator());
    auto copy_region = vk::BufferCopy2{}
                           .setSize(sizeof(renderer::UniformData))
                           .setSrcOffset(staging_block.element_offset)
                           .setDstOffset(0);
    auto transfer = Transfer{};
    transfer.block_byte_size = sizeof(renderer::UniformData);
    transfer.copy_region = copy_region;
    transfer.instance_transfer = false;
    m_schedule_transfers(transfer, current_frame);
}

void SceneData::remove_mesh(effect::renderer::MeshID id) {
    auto mesh = m_meshes.pop(id).value();
    m_vertex_buffer.allocator().free_range(mesh.vertex_memory_info);
    m_index_buffer.allocator().free_range(mesh.index_memory_info);
}

void SceneData::remove_material(effect::renderer::MaterialID id) {
    m_materials.pop(id);
}

void SceneData::remove_sampler(const Device& device,
                               renderer::SamplerID sampler) {
    m_textures.remove_sampler(device, sampler);
}
void SceneData::remove_texture(const Device& device,
                               renderer::TextureID texture) {
    m_textures.remove_texture(device, texture);
}

void SceneData::remove_instance_block(
    effect::renderer::RenderInstanceBlockID id) {
    auto block = m_instances.pop(id).value();
    m_instance_buffer_allocator.free_range(block.memory_info);
}
