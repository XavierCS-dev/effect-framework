#ifndef EFFECT_VULKAN_MATERIAL_HPP
#define EFFECT_VULKAN_MATERIAL_HPP

#include <effect_renderer/common.h>
namespace effect::renderer::vulkan {
struct Material {
    EfeTextureID texture;
    EfeSamplerID sampler;
};
} // namespace effect::renderer::vulkan

#endif
