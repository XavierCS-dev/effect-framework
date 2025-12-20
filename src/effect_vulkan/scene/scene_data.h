#ifndef EFFECT_VULKAN_SCENE_DATA_H
#define EFFECT_VULKAN_SCENE_DATA_H

#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/image/draw_image.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include "effect_vulkan/texture/texture_pool.h"
namespace effect::api::vulkan {

struct SceneData {
    Buffer m_vertex_buffer;
    Buffer m_index_buffer;
    Buffer m_instance_buffer;
    DrawImage m_target_image;
    // contains both the global scene and the texturepool descriptors
    Pipeline m_pipeline;
    TexturePool m_textures;
    DescriptorPool m_scene_pool;
    DescriptorSet m_scene_set;
};
} // namespace effect::api::vulkan

#endif
