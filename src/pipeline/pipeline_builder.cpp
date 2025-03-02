#include "pipeline_builder.h"
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

PipelineBuilder&
PipelineBuilder::set_create_flags(vk::PipelineCreateFlags flags) {
    this->flags = flags;
    return *this;
}

PipelineBuilder& PipelineBuilder::set_pnext(void* pnext) {
    this->pnext = pnext;
    return *this;
}

PipelineBuilder& PipelineBuilder::add_shader_stage(
    vk::PipelineShaderStageCreateInfo shader_stage) {
    this->shader_stages.emplace_back(shader_stage);
    return *this;
}

PipelineBuilder& PipelineBuilder::set_vertex_input_state(
    vk::PipelineVertexInputStateCreateInfo input_state) {
    this->vertex_input_state = input_state;
    return *this;
}

PipelineBuilder& PipelineBuilder::set_input_assembly_state(
    vk::PipelineInputAssemblyStateCreateInfo input_state) {
    this->input_assembly_state = input_state;
    return *this;
}

PipelineBuilder& PipelineBuilder::set_tessellation_state(
    vk::PipelineTessellationStateCreateInfo tessellation_state) {
    this->tessellation_state = tessellation_state;
    return *this;
}

PipelineBuilder& PipelineBuilder::set_viewport_state(
    vk::PipelineViewportStateCreateInfo viewport_state) {
    this->viewport_state = viewport_state;
    return *this;
}

PipelineBuilder& PipelineBuilder::set_rasterisation_state(
    vk::PipelineRasterizationStateCreateInfo rasterisation_state) {
    this->rasterisation_state = rasterisation_state;
    return *this;
}

PipelineBuilder& PipelineBuilder::set_multisample_state(
    vk::PipelineMultisampleStateCreateInfo multi_sample_state) {
    this->multisample_state = multi_sample_state;
    return *this;
}

PipelineBuilder& PipelineBuilder::set_depth_stencil_state(
    vk::PipelineDepthStencilStateCreateInfo depth_stencil_state) {
    this->depth_stencil_state = depth_stencil_state;
    return *this;
}

PipelineBuilder& PipelineBuilder::set_colour_blend_state(
    vk::PipelineColorBlendStateCreateInfo colour_blend_state) {
    this->colour_blend_state = colour_blend_state;
    return *this;
}

PipelineBuilder& PipelineBuilder::set_dynamic_state(
    vk::PipelineDynamicStateCreateInfo dynamic_state) {
    this->dynamic_state = dynamic_state;
    return *this;
}
