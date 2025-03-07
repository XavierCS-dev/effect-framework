#ifndef EFFECT_PIPELINE_BUILDER_H
#define EFFECT_PIPELINE_BUILDER_H

#include "util_macros.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class PipelineBuilder {
  public:
    SETTER(vk::PipelineCreateFlags, flags, flags)
    SETTER(void*, next, next)
    SETTER(std::vector<vk::PipelineShaderStageCreateInfo>, shader_stages,
           shader_stages)
    SETTER_EMPLACE(vk::PipelineShaderStageCreateInfo, shader_stages,
                   shader_stage)
    // Shouldn't be needed in the context of BufferDeviceAddress
    SETTER(vk::PipelineVertexInputStateCreateInfo, vertex_input_state,
           input_state)
    SETTER(vk::PipelineInputAssemblyStateCreateInfo, input_assembly_state,
           input_state)
    // Optional unless tessellation is used
    SETTER(vk::PipelineTessellationStateCreateInfo, tessellation_state, state)
    // Set scissors and viewport stuff to nullptr as using dynamic versions
    SETTER(vk::PipelineViewportStateCreateInfo, viewport_state, state)
    SETTER(vk::PipelineRasterizationStateCreateInfo, rasterisation_state,
           rasterisation_state)
    SETTER(vk::PipelineMultisampleStateCreateInfo, multisample_state, state)
    SETTER(vk::PipelineDepthStencilStateCreateInfo, depth_stencil_state, state)
    SETTER(vk::PipelineColorBlendStateCreateInfo, colour_blend_state, state)
    SETTER(vk::PipelineDynamicStateCreateInfo, dynamic_state, state)

    vk::PipelineCreateFlags flags{};
    void* next{};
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
