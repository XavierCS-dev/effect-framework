#ifndef EFFECT_VULKAN_SCENE_DATA_IMPL_H
#define EFFECT_VULKAN_SCENE_DATA_IMPL_H

#include "effect_renderer/common.hpp"
#include "effect_renderer/gen_vec/gen_vec.hpp"
#include "effect_renderer/primitives/model_data.hpp"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/descriptors/descriptor_set.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/draw_image.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/rendering/material.h"
#include "effect_vulkan/rendering/mesh.h"
#include "effect_vulkan/rendering/render_instance.h"
#include "effect_vulkan/texture/texture_pool.h"
#include "effect_vulkan/transfer/data_writer.h"
#include "vulkan/vulkan.hpp"
#include <effect_renderer/primitives/model_data.hpp>
#include <effect_renderer/primitives/render_instance_data.hpp>
#include <effect_renderer/primitives/uniform_data.hpp>
#include <effect_renderer/primitives/vertex.hpp>
#include <effect_renderer/scene_data/scene_data.hpp>
#include <utility>
#include <vulkan/vulkan_core.h>

namespace effect::renderer {

class SceneData::Impl {
  public:
    GETTER_REF_MUT(vertex_buffer)
    GETTER_REF_MUT(index_buffer)
    GETTER_REF_MUT(target_image)
    GETTER_REF_MUT(pipeline)
    GETTER_REF_MUT(textures)
    GETTER_REF_MUT(materials)
    GETTER_REF_MUT(meshes)
    GETTER_REF_MUT(instances)
    GETTER_REF_MUT(frame_data)

    struct Transfer {
        vk::BufferCopy2 copy_region;
        size_t block_byte_size;
        bool instance_transfer;
    };

    struct FrameData {
        api::vulkan::UnmanagedBuffer<renderer::RenderInstanceData>
            instance_buffer;
        api::vulkan::UnmanagedBuffer<renderer::UniformData> uniform_data;
        api::vulkan::DescriptorPool descriptor_pool;
        // The uniform buffer shouldn't grow in size, therefore no realloc and
        // descriptor set doesn't need to be updated
        api::vulkan::DescriptorSet descriptor_set;
        std::vector<Transfer> transfers{};
    };

    Impl(api::vulkan::ManagedBuffer<renderer::Vertex> vertex_buffer,
         api::vulkan::ManagedBuffer<uint32_t> index_buffer,
         api::vulkan::DrawImage target_image, api::vulkan::Pipeline pipeline,
         api::vulkan::TexturePool textures,
         api::vulkan::ManagedBuffer<uint8_t> frame_staging_buffer,
         std::vector<FrameData> frame_data)
        : m_vertex_buffer{std::move(vertex_buffer)},
          m_index_buffer{std::move(index_buffer)},
          m_target_image{std::move(target_image)},
          m_pipeline{std::move(pipeline)}, m_textures{std::move(textures)},
          m_frame_staging_buffer{std::move(frame_staging_buffer)},
          m_frame_data{std::move(frame_data)} {}

    void flush_transfers(const api::vulkan::Device& device,
                         const api::vulkan::Queue& queue,
                         api::vulkan::DataWriter& data_writer, uint64_t frame);

    renderer::MeshID insert_mesh(const api::vulkan::Device& device,
                                 const api::vulkan::Queue& queue,
                                 api::vulkan::DataWriter& data_writer,
                                 const renderer::ModelMesh& model_mesh);
    renderer::MeshID insert_mesh(const api::vulkan::Device& device,
                                 const api::vulkan::Queue& queue,
                                 api::vulkan::DataWriter& data_writer,
                                 const renderer::CombinedMesh& model_mesh);
    renderer::MaterialID
    insert_material(const renderer::ModelMaterial& material);
    renderer::TextureID insert_texture(const api::vulkan::Device& device,
                                       const api::vulkan::Queue& queue,
                                       api::vulkan::DataWriter& data_writer,
                                       const renderer::ModelImage& image,
                                       renderer::SamplerID sampler);
    renderer::SamplerID insert_sampler(const api::vulkan::Device& device,
                                       renderer::ModelSampler sampler);
    renderer::RenderInstanceBlockID
    insert_instances(const api::vulkan::Device& device,
                     const api::vulkan::Queue& queue,
                     api::vulkan::DataWriter& data_writer,
                     std::span<renderer::RenderInstanceData> instances,
                     renderer::MeshID mesh, uint32_t current_frame);

    void update_instances(const api::vulkan::Device& device,
                          const api::vulkan::Queue& queue,
                          api::vulkan::DataWriter& data_writer,
                          renderer::RenderInstanceBlockID id,
                          std::span<renderer::RenderInstanceData> data,
                          uint64_t current_frame);

    void update_uniforms(const api::vulkan::Device& device,
                         const api::vulkan::Queue& queue,
                         api::vulkan::DataWriter& data_writer,
                         const renderer::UniformData& data, uint64_t frame);

    void remove_mesh(renderer::MeshID id);
    void remove_material(renderer::MaterialID material);
    void remove_sampler(const api::vulkan::Device& device,
                        renderer::SamplerID sampler);
    void remove_texture(const api::vulkan::Device& device,
                        renderer::TextureID texture);
    void remove_instance_block(renderer::RenderInstanceBlockID id);

    void destroy(const api::vulkan::Device& device) {
        m_vertex_buffer.destroy(device);
        m_index_buffer.destroy(device);
        for (auto& frame : m_frame_data) {
            frame.uniform_data.destroy(device);
            frame.instance_buffer.destroy(device);
            frame.descriptor_pool.destroy(device);
            frame.descriptor_set.destroy(device);
        }
        m_frame_staging_buffer.destroy(device);
        m_target_image.destroy(device);
        m_pipeline.destroy(device);
        m_textures.destroy(device);
    }

  private:
    void m_schedule_transfers(Transfer transfer, uint64_t current_frame);
    api::vulkan::ManagedBuffer<renderer::Vertex> m_vertex_buffer;
    api::vulkan::ManagedBuffer<uint32_t> m_index_buffer;
    api::vulkan::DrawImage m_target_image;
    api::vulkan::Pipeline m_pipeline;
    api::vulkan::TexturePool m_textures;
    renderer::GenVec<api::vulkan::Material> m_materials;
    renderer::GenVec<api::vulkan::Mesh> m_meshes;
    renderer::GenVec<api::vulkan::RenderInstanceBlock> m_instances;
    api::vulkan::BufferAllocator<renderer::RenderInstanceData>
        m_instance_buffer_allocator{};
    api::vulkan::BufferAllocator<renderer::UniformData>
        m_uniform_buffer_allocator{};
    api::vulkan::ManagedBuffer<uint8_t> m_frame_staging_buffer;
    std::vector<FrameData> m_frame_data;
};
} // namespace effect::renderer

#endif
