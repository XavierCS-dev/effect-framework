#ifndef EFFECT_VULKAN_MATERIAL_H
#define EFFECT_VULKAN_MATERIAL_H

#include "effect_vulkan/common.h"
namespace effect::api::vulkan {
struct Material {
    TextureID texture;
    SamplerID sampler;
};
} // namespace effect::api::vulkan

#endif
