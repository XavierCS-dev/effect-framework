#ifndef EFFECT_PIPELINE_DESCRIPTORS_H
#define EFFECT_PIPELINE_DESCRIPTORS_H

#include "util_macros.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

struct PipelineDepthBiasDescriptor {
    SETTER(bool, depth_bias_enable, enable)
    SETTER(float, depth_bias_constant_factor, factor)
    SETTER(float, depth_bias_clamp, clamp)
    SETTER(float, depth_bias_slope_factor, factor)

    bool depth_bias_enable{};
    float depth_bias_constant_factor{};
    float depth_bias_clamp{};
    float depth_bias_slope_factor{};
};

class PipelineLayoutBuilder {
  public:
    SETTER(void*, next, next)
    SETTER(vk::PipelineLayoutCreateFlags, flags, flags)
    SETTER(std::vector<vk::DescriptorSetLayout>, layouts, layout)
    SETTER_EMPLACE(vk::DescriptorSetLayout, layouts, layout)
    SETTER(std::vector<vk::PushConstantRange>, push_constant_ranges, ranges)
    SETTER_EMPLACE(vk::PushConstantRange, push_constant_ranges,
                   push_constant_range)

    void* next{};
    vk::PipelineLayoutCreateFlags flags{};
    std::vector<vk::DescriptorSetLayout> layouts{};
    std::vector<vk::PushConstantRange> push_constant_ranges{};
    vk::PipelineLayout build(vk::Device device);
};

class ShaderModuleBuilder {
  public:
    SETTER(void*, next, next)
    SETTER(vk::ShaderModuleCreateFlags, flags, flags)
    SETTER(std::string, code_path, path)
    vk::ShaderModule build(vk::Device device);

    void* next{};
    vk::ShaderModuleCreateFlags flags{};
    std::string code_path{};
};

} // namespace effect

#endif
