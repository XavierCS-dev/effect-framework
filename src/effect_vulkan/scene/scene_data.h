#ifndef EFFECT_VULKAN_SCENE_DATA_H
#define EFFECT_VULKAN_SCENE_DATA_H

#include "effect/common.h"
#include "effect/gen_vec/gen_vec.h"
#include "effect/primitives/model_data.h"
#include "effect/primitives/render_instance_data.h"
#include "effect/primitives/uniform_data.h"
#include "effect/primitives/vertex.h"
#include "effect_vulkan/buffers/buffer.h"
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
namespace effect::api::vulkan {

struct SceneData {
    struct Transfer {
        vk::BufferCopy2 buffer_copy;
        size_t block_size;
    };
    struct FrameData {
        Buffer<RenderInstanceData> instance_buffer;
        Buffer<UniformData> uniform_data;
        DescriptorPool descriptor_pool;
        // The uniform buffer shouldn't grow in size, therefore no realloc and
        // descriptor set doesn't need to be updated
        DescriptorSet descriptor_set;
        std::vector<Transfer> transfers{};
    };

    std::vector<FrameData> frame_data;
    Buffer<Vertex> vertex_buffer;
    Buffer<uint32_t> index_buffer;
    DrawImage target_image;
    // contains both the global scene and the texturepool descriptors
    Pipeline pipeline;
    TexturePool textures;
    Buffer<uint8_t> frame_staging_buffer;
    GenVec<Material> materials;
    GenVec<Mesh> meshes;
    GenVec<RenderInstanceBlock> instances;
    // Required to make sure per frame data is coherent between each other

    void flush_transfers(const Device& device, const Queue& queue,
                         DataWriter& data_writer, uint64_t frame);
    void schedule_transfers(vk::BufferCopy2 copy_region,
                            size_t block_size_bytes, uint64_t current_frame);

    MeshID insert_mesh(const Device& device, const Queue& queue,
                       DataWriter& data_writer, const ModelMesh& model_mesh);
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
        vertex_buffer.destroy(device);
        index_buffer.destroy(device);
        for (auto& frame : frame_data) {
            frame.uniform_data.destroy(device);
            frame.instance_buffer.destroy(device);
            frame.descriptor_pool.destroy(device);
            frame.descriptor_set.destroy(device);
        }
        frame_staging_buffer.destroy(device);
        target_image.destroy(device);
        pipeline.destroy(device);
        textures.destroy(device);
    }
};
} // namespace effect::api::vulkan

#endif
