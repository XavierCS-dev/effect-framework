#ifndef EFFECT_VULKAN_MATERIAL_H
#define EFFECT_VULKAN_MATERIAL_H

#include <effect_renderer/common.hpp>
namespace effect::api::vulkan {
struct Material {
    renderer::TextureID texture;
    renderer::SamplerID sampler;
};
} // namespace effect::api::vulkan

#endif
