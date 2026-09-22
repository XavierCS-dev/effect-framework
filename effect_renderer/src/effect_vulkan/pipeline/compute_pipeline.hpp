#ifndef EFFECT_VULKAN_COMPUTE_PIPELINE_HPP
#define EFFECT_VULKAN_COMPUTE_PIPELINE_HPP

#include "effect_renderer/common.hpp"
#include "effect_vulkan/common.hpp"
namespace effect::renderer::vulkan {

struct ComputePipelineDesc {
    ShaderDesc shader{};
    std::vector<ImageCapability> image_capabilities{};
};

} // namespace effect::renderer::vulkan

#endif
