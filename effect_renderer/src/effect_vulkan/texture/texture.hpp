#ifndef EFFECT_VULKAN_TEXTURE_HPP
#define EFFECT_VULKAN_TEXTURE_HPP

#include "effect_renderer/common.hpp"
#include "effect_vulkan/image/image.hpp"
namespace effect::renderer::vulkan {

struct Texture {
    ImageID image;
    SamplerID sampler;
};

} // namespace effect::renderer::vulkan

#endif
