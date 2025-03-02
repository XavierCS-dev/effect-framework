#ifndef EFFECT_PIPELINE_BUILDER_H
#define EFFECT_PIPELINE_BUILDER_H

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class PipelineBuilder {
  public:
    PipelineBuilder& set_create_flags(vk::PipelineCreateFlags flags);
    PipelineBuilder& set_pnext(void* pnext);
    PipelineBuilder&
    add_shader_stage(vk::PipelineShaderStageCreateInfo shader_stage);
    // Shouldn't be needed in the context of BufferDeviceAddress
    PipelineBuilder&
    set_vertex_input_state(vk::PipelineVertexInputStateCreateInfo input_state);
    PipelineBuilder& set_input_assembly_state(
        vk::PipelineInputAssemblyStateCreateInfo input_state);
    // Optional unless tessellation is used
    PipelineBuilder& set_tessellation_state(
        vk::PipelineTessellationStateCreateInfo tessellation_state);
    // Set scissors and viewport stuff to nullptr as using dynamic versions
    PipelineBuilder&
    set_viewport_state(vk::PipelineViewportStateCreateInfo viewport_state);

    PipelineBuilder& set_rasterisation_state(
        vk::PipelineRasterizationStateCreateInfo rasterisation_state);

    PipelineBuilder& set_multisample_state(
        vk::PipelineMultisampleStateCreateInfo multisample_state);

    PipelineBuilder& set_depth_stencil_state(
        vk::PipelineDepthStencilStateCreateInfo depth_stencil_state);

    PipelineBuilder& set_colour_blend_state(
        vk::PipelineColorBlendStateCreateInfo colour_blend_state);

    PipelineBuilder&
    set_dynamic_state(vk::PipelineDynamicStateCreateInfo dynamic_state);

    vk::PipelineCreateFlags flags{};
    void* pnext{};
    std::vector<vk::PipelineShaderStageCreateInfo> shader_stages{};
    vk::PipelineVertexInputStateCreateInfo vertex_input_state{};
    vk::PipelineInputAssemblyStateCreateInfo input_assembly_state{};
    vk::PipelineTessellationStateCreateInfo tessellation_state{};
    vk::PipelineViewportStateCreateInfo viewport_state{};
    vk::PipelineRasterizationStateCreateInfo rasterisation_state{};
    vk::PipelineMultisampleStateCreateInfo multisample_state{};
    vk::PipelineDepthStencilStateCreateInfo depth_stencil_state{};
    vk::PipelineColorBlendStateCreateInfo colour_blend_state{};
    vk::PipelineDynamicStateCreateInfo dynamic_state{};
};

} // namespace effect
#endif
