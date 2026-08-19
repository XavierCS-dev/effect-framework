#ifndef EFFECT_VULKAN_GRAPHICS_PIPELINE_HPP
#define EFFECT_VULKAN_GRAPHICS_PIPELINE_HPP

#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
namespace effect::renderer::vulkan {
struct GraphicsPipleine {
    Pipeline pipeline;
    DescriptorSet descriptor_set;
};
} // namespace effect::renderer::vulkan

#endif
