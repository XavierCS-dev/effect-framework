#ifndef EFFECT_VULKAN_MATERIAL_H
#define EFFECT_VULKAN_MATERIAL_H

#include "effect_vulkan/common.h"
#include "effect_vulkan/pipeline/pipeline_builder.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

// Can create material instance struct later with adjustments to roughness etc
struct Material {
    TextureID texture{};
    SamplerID sampler{};
};

} // namespace effect::api::vulkan

#endif
