#ifndef EFFECT_VULKAN_MATERIAL_H
#define EFFECT_VULKAN_MATERIAL_H

#include <effect_renderer/common.h>
namespace effect::api::vulkan {
struct Material {
    EfeTextureID texture;
    EfeSamplerID sampler;
};
} // namespace effect::api::vulkan

#endif
