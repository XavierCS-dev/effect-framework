#ifndef EFFECT_VULKAN_SCENE_DATA_H
#define EFFECT_VULKAN_SCENE_DATA_H

#include "effect/common.h"
#include "effect/gen_vec/gen_vec.h"
#include "effect/primitives/model_data.h"
#include "effect/primitives/render_instance_data.h"
#include "effect/primitives/vertex.h"
#include "effect_vulkan/buffers/buffer.h"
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
#include <span>
namespace effect::api::vulkan {

struct SceneData {
    Buffer vertex_buffer;
    Buffer index_buffer;
    // frames in flight, create an array of instance buffers then use frame in
    // flight to get the right one.
    Buffer instance_buffer;
    Buffer uniform_data;
    DrawImage target_image;
    // contains both the global scene and the texturepool descriptors
    Pipeline pipeline;
    TexturePool textures;
    DescriptorPool scene_pool;
    DescriptorSet scene_set;
    GenVec<Material> materials;
    GenVec<Mesh> meshes;
    GenVec<RenderInstanceBlock> instances;

    MeshID insert_mesh(const Device& device, const Queue& queue,
                       DataWriter& data_writer, const ModelMesh& model_mesh);
    MaterialID insert_material(ModelMaterial material);
    // Maybe move sampelr ID etc to common
    TextureID insert_texture(const Device& device, const Queue& queue,
                             DataWriter& data_writer, const ModelImage& image,
                             SamplerID sampler);
    SamplerID insert_sampler(const Device& device, ModelSampler sampler);
    RenderInstanceBlockID
    insert_instances(const Device& device, const Queue& queue,
                     DataWriter& data_writer,
                     std::span<RenderInstanceData> instances, MeshID mesh);

    void destroy(const Device& device) {
        vertex_buffer.destroy(device);
        index_buffer.destroy(device);
        uniform_data.destroy(device);
        instance_buffer.destroy(device);
        target_image.destroy(device);
        pipeline.destroy(device);
        textures.destroy(device);
        scene_pool.destroy(device);
        scene_set.destroy(device);
    }
};
} // namespace effect::api::vulkan

#endif
