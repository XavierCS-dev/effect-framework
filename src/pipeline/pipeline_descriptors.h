#ifndef EFFECT_PIPELINE_DESCRIPTORS_H
#define EFFECT_PIPELINE_DESCRIPTORS_H

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class PipelineLayoutBuilder {
  public:
    PipelineLayoutBuilder& set_pnext(void* pnext);
    PipelineLayoutBuilder& set_flags(vk::PipelineLayoutCreateFlags flags);
    PipelineLayoutBuilder& add_layout(vk::DescriptorSetLayout layout);
    PipelineLayoutBuilder& add_push_constant_range(vk::PushConstantRange range);

    void* pnext{};
    vk::PipelineLayoutCreateFlags flags{};
    std::vector<vk::DescriptorSetLayout> layouts{};
    std::vector<vk::PushConstantRange> push_constant_ranges{};
    vk::PipelineLayout build(vk::Device device);
};

class ShaderModuleBuilder {
  public:
    ShaderModuleBuilder& set_pnext(void* pnext);
    ShaderModuleBuilder& set_flags(vk::ShaderModuleCreateFlags flags);
    ShaderModuleBuilder& set_code_path(std::string path);
    vk::ShaderModule build(vk::Device device);

    void* pnext{};
    vk::ShaderModuleCreateFlags flags{};
    std::string code_path{};
};

} // namespace effect

#endif
