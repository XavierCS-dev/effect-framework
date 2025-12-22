#ifndef EFFECT_VULKAN_SCENE_DATA_H
#define EFFECT_VULKAN_SCENE_DATA_H

#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/draw_image.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include "effect_vulkan/texture/texture_pool.h"
namespace effect::api::vulkan {

struct SceneData {
    Buffer vertex_buffer;
    Buffer index_buffer;
    Buffer instance_buffer;
    Buffer uniform_data;
    DrawImage target_image;
    // contains both the global scene and the texturepool descriptors
    Pipeline pipeline;
    TexturePool textures;
    DescriptorPool scene_pool;
    DescriptorSet scene_set;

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
