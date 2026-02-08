#ifndef EFFECT_VULKAN_TEXTURE_H
#define EFFECT_VULKAN_TEXTURE_H

#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/image/image.h"
#include "vulkan/vulkan.hpp"
#include <effect_renderer/common.h>
namespace effect::api::vulkan {

// This class likely won't be around for long

class Queue;
class DataWriter;

struct TextureDesc {
    const Device& device;
    const Queue& queue;
    DataWriter& writer;
    vk::Extent2D extent{};
    vk::Format format{};
    EfeSamplerID sampler{};
    const renderer::ImageData* image;
};

struct Texture {
    static Texture build(const TextureDesc& desc);
    EfeSamplerID sampler;
    Image image;
};

} // namespace effect::api::vulkan

#endif
