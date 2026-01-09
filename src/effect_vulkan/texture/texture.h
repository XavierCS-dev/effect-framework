#ifndef EFFECT_VULKAN_TEXTURE_H
#define EFFECT_VULKAN_TEXTURE_H

#include "effect_vulkan/image/image.h"
#include <effect_renderer/common.hpp>
namespace effect::api::vulkan {

// This class likely won't be around for long

struct Texture {
    renderer::SamplerID sampler;
    Image image;
};

} // namespace effect::api::vulkan

#endif
