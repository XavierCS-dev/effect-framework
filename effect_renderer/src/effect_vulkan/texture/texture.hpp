#ifndef EFFECT_VULKAN_TEXTURE_HPP
#define EFFECT_VULKAN_TEXTURE_HPP

#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/image/image.hpp"
#include "vulkan/vulkan.hpp"
#include <effect_renderer/common.h>
namespace effect::renderer::vulkan {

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

} // namespace effect::renderer::vulkan

#endif
