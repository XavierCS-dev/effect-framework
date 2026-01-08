#ifndef EFFECT_VULKAN_SCENE_DATA_H
#define EFFECT_VULKAN_SCENE_DATA_H

#include "effect/common.h"
#include "effect/gen_vec/gen_vec.h"
#include "effect/primitives/model_data.h"
#include "effect/primitives/render_instance_data.h"
#include "effect/primitives/uniform_data.h"
#include "effect/primitives/vertex.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/descriptors/descriptor_pool.h"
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
#include <array>
#include <span>
#include <utility>
#include <vulkan/vulkan_core.h>
namespace effect::api::vulkan {

class SceneData {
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
        UnmanagedBuffer<RenderInstanceData> instance_buffer;
        UnmanagedBuffer<UniformData> uniform_data;
        DescriptorPool descriptor_pool;
        // The uniform buffer shouldn't grow in size, therefore no realloc and
        // descriptor set doesn't need to be updated
        DescriptorSet descriptor_set;
        std::vector<Transfer> transfers{};
    };

    SceneData(ManagedBuffer<Vertex> vertex_buffer,
              ManagedBuffer<uint32_t> index_buffer, DrawImage target_image,
              Pipeline pipeline, TexturePool textures,
              ManagedBuffer<uint8_t> frame_staging_buffer,
              std::vector<FrameData> frame_data)
        : m_vertex_buffer{std::move(vertex_buffer)},
          m_index_buffer{std::move(index_buffer)},
          m_target_image{std::move(target_image)},
          m_pipeline{std::move(pipeline)}, m_textures{std::move(textures)},
          m_frame_staging_buffer{std::move(frame_staging_buffer)},
          m_frame_data{std::move(frame_data)} {}

    void flush_transfers(const Device& device, const Queue& queue,
                         DataWriter& data_writer, uint64_t frame);

    MeshID insert_mesh(const Device& device, const Queue& queue,
                       DataWriter& data_writer, const ModelMesh& model_mesh);
    MeshID insert_mesh(const Device& device, const Queue& queue,
                       DataWriter& data_writer, const CombinedMesh& model_mesh);
    MaterialID insert_material(ModelMaterial material);
    TextureID insert_texture(const Device& device, const Queue& queue,
                             DataWriter& data_writer, const ModelImage& image,
                             SamplerID sampler);
    SamplerID insert_sampler(const Device& device, ModelSampler sampler);
    RenderInstanceBlockID
    insert_instances(const Device& device, const Queue& queue,
                     DataWriter& data_writer,
                     std::span<RenderInstanceData> instances, MeshID mesh,
                     uint32_t current_frame);

    void update_instances(const Device& device, const Queue& queue,
                          DataWriter& data_writer, RenderInstanceBlockID id,
                          std::span<RenderInstanceData> data,
                          uint64_t current_frame);

    void update_uniforms(const Device& device, const Queue& queue,
                         DataWriter& data_writer, const UniformData& data,
                         uint64_t frame);

    void remove_mesh(MeshID id);
    void remove_material(MaterialID material);
    void remove_sampler(const Device& device, SamplerID sampler);
    void remove_texture(const Device& device, TextureID texture);
    void remove_instance_block(RenderInstanceBlockID id);

    void destroy(const Device& device) {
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
    ManagedBuffer<Vertex> m_vertex_buffer;
    ManagedBuffer<uint32_t> m_index_buffer;
    DrawImage m_target_image;
    Pipeline m_pipeline;
    TexturePool m_textures;
    GenVec<Material> m_materials;
    GenVec<Mesh> m_meshes;
    GenVec<RenderInstanceBlock> m_instances;
    BufferAllocator<RenderInstanceData> m_instance_buffer_allocator{};
    BufferAllocator<UniformData> m_uniform_buffer_allocator{};
    ManagedBuffer<uint8_t> m_frame_staging_buffer;
    std::vector<FrameData> m_frame_data;
};
} // namespace effect::api::vulkan

#endif
