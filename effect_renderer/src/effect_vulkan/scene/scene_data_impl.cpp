#include "effect_renderer/common.hpp"
#include "effect_renderer/primitives/model_data.hpp"
#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_renderer/primitives/vertex.hpp"
#include "effect_renderer/renderer/graphics_handles.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include "effect_vulkan/buffers/buffer_allocator.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/renderer/graphics_handles_impl.h"
#include "effect_vulkan/rendering/material.h"
#include "effect_vulkan/rendering/mesh.h"
#include "effect_vulkan/rendering/render_instance.h"
#include "effect_vulkan/scene/scene_data_impl.h"
#include "effect_vulkan/texture/sampler.h"
#include "effect_vulkan/transfer/data_writer.h"
#include "vulkan/vulkan.hpp"
#include <format>
#include <vector>

using namespace effect::api::vulkan;

effect::renderer::MeshID effect::renderer::SceneData::Impl::insert_mesh(
    const Device& device, const Queue& queue, DataWriter& data_writer,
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

effect::renderer::MeshID effect::renderer::SceneData::Impl::insert_mesh(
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

effect::renderer::MaterialID effect::renderer::SceneData::Impl::insert_material(
    const effect::renderer::ModelMaterial& model_material) {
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

effect::renderer::TextureID effect::renderer::SceneData::Impl::insert_texture(
    const Device& device, const Queue& queue, DataWriter& writer,
    const renderer::ModelImage& image, renderer::SamplerID sampler) {
    return m_textures.create_texture(device, queue, writer, image.data,
                                     sampler);
}

effect::renderer::SamplerID effect::renderer::SceneData::Impl::insert_sampler(
    const Device& device, renderer::ModelSampler sampler) {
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

effect::renderer::RenderInstanceBlockID
effect::renderer::SceneData::Impl::insert_instances(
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

void effect::renderer::SceneData::Impl::flush_transfers(const Device& device,
                                                        const Queue& queue,
                                                        DataWriter& data_writer,
                                                        uint64_t frame_index) {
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

void effect::renderer::SceneData::Impl::m_schedule_transfers(
    Transfer transfer, uint64_t current_frame) {
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        if (i == current_frame) {
            continue;
        }
        auto& frame = m_frame_data[i];
        frame.transfers.push_back(transfer);
    }
}

void effect::renderer::SceneData::Impl::update_instances(
    const Device& device, const Queue& queue, DataWriter& data_writer,
    renderer::RenderInstanceBlockID id,
    std::span<renderer::RenderInstanceData> data, uint64_t current_frame) {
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

void effect::renderer::SceneData::Impl::update_uniforms(
    const Device& device, const Queue& queue, DataWriter& data_writer,
    const renderer::UniformData& data, uint64_t current_frame) {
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

void effect::renderer::SceneData::Impl::remove_mesh(
    effect::renderer::MeshID id) {
    auto mesh = m_meshes.pop(id).value();
    m_vertex_buffer.allocator().free_range(mesh.vertex_memory_info);
    m_index_buffer.allocator().free_range(mesh.index_memory_info);
}

void effect::renderer::SceneData::Impl::remove_material(
    effect::renderer::MaterialID id) {
    m_materials.pop(id);
}

void effect::renderer::SceneData::Impl::remove_sampler(
    const Device& device, renderer::SamplerID sampler) {
    m_textures.remove_sampler(device, sampler);
}
void effect::renderer::SceneData::Impl::remove_texture(
    const Device& device, renderer::TextureID texture) {
    m_textures.remove_texture(device, texture);
}

void effect::renderer::SceneData::Impl::remove_instance_block(
    effect::renderer::RenderInstanceBlockID id) {
    auto block = m_instances.pop(id).value();
    m_instance_buffer_allocator.free_range(block.memory_info);
}

void effect::renderer::SceneData::flush_transfers(
    renderer::GraphicsHandles& handles, uint64_t frame) {
    m_impl->flush_transfers(handles.device, handles.queue, handles.writer,
                            frame);
}

effect::renderer::MeshID
effect::renderer::SceneData::insert_mesh(renderer::GraphicsHandles& handles,
                                         const renderer::CombinedMesh& mesh) {
    return m_impl->insert_mesh(handles.device, handles.queue, handles.writer,
                               mesh);
}

effect::renderer::MaterialID effect::renderer::SceneData::insert_material(
    const renderer::CombinedMaterial& material) {
    return m_impl->insert_material(
        effect::renderer::ModelMaterial{.name = material.name,
                                        .texture_id = material.texture,
                                        .sampler_id = material.sampler,
                                        .metallic = material.metallic,
                                        .roughness = material.roughness});
}

effect::renderer::TextureID effect::renderer::SceneData::insert_texture(
    renderer::GraphicsHandles& handles, const renderer::CombinedImage& image,
    renderer::SamplerID sampler) {
    return m_impl->insert_texture(
        handles.device, handles.queue, handles.writer,
        ModelImage{.name = image.name, .data = image.data}, sampler);
}

effect::renderer::SamplerID
effect::renderer::SceneData::insert_sampler(renderer::GraphicsHandles& handles,
                                            renderer::CombinedSampler sampler) {
    return m_impl->insert_sampler(
        handles.device, ModelSampler{.name = "",
                                     .mag_filter = sampler.mag_filter,
                                     .min_filter = sampler.min_filter});
}

effect::renderer::RenderInstanceBlockID
effect::renderer::SceneData::insert_instances(
    renderer::GraphicsHandles& handles,
    std::span<renderer::RenderInstanceData> instances, renderer::MeshID mesh,
    uint64_t current_frame) {
    return m_impl->insert_instances(handles.device, handles.queue,
                                    handles.writer, instances, mesh,
                                    current_frame);
}

void effect::renderer::SceneData::update_instances(
    renderer::GraphicsHandles& handles, renderer::RenderInstanceBlockID id,
    std::span<renderer::RenderInstanceData> data, uint64_t current_frame) {
    m_impl->update_instances(handles.device, handles.queue, handles.writer, id,
                             data, current_frame);
}

void effect::renderer::SceneData::update_uniforms(
    renderer::GraphicsHandles& handles, const renderer::UniformData& data,
    uint64_t frame) {
    m_impl->update_uniforms(handles.device, handles.queue, handles.writer, data,
                            frame);
}

void effect::renderer::SceneData::remove_mesh(renderer::MeshID mesh) {
    m_impl->remove_mesh(mesh);
}

void effect::renderer::SceneData::remove_material(
    renderer::MaterialID material) {
    m_impl->remove_material(material);
}

void effect::renderer::SceneData::remove_sampler(GraphicsHandles& handles,
                                                 renderer::SamplerID sampler) {
    m_impl->remove_sampler(handles.device, sampler);
}

void effect::renderer::SceneData::remove_texture(GraphicsHandles& handles,
                                                 renderer::TextureID texture) {
    m_impl->remove_texture(handles.device, texture);
}

void effect::renderer::SceneData::remove_instance_block(
    renderer::RenderInstanceBlockID id) {
    m_impl->remove_instance_block(id);
}

effect::renderer::SceneData::SceneData(
    std::unique_ptr<renderer::SceneData::Impl> impl)
    : m_impl{std::move(impl)} {}
effect::renderer::SceneData::SceneData(renderer::SceneData&&) = default;
effect::renderer::SceneData::~SceneData() = default;
