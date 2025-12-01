#ifndef EFFECT_VULKAN_MATERIAL_H
#define EFFECT_VULKAN_MATERIAL_H

#include "effect_vulkan/common.h"
#include "effect_vulkan/pipeline/pipeline_builder.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

struct MaterialPipeline {
    vk::Pipeline pipeline{};
    vk::PipelineLayout layout{};
};

// Can create material instance struct later with adjustments to roughness etc
struct Material {
    PipelineID pipeline{};
    TextureID texture{};
    SamplerID sampler{};
    MaterialType type{};
};

} // namespace effect::api::vulkan

#endif
