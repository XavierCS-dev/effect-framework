#ifndef EFFECT_VULKAN_TEXTURE_H
#define EFFECT_VULKAN_TEXTURE_H

#include "effect_vulkan/common.h"
#include "effect_vulkan/image/image.h"
namespace effect::api::vulkan {

// This class likely won't be around for long

struct Texture {
    TextureID id;
    SamplerID sampler;
    Image image;
};

} // namespace effect::api::vulkan

#endif
