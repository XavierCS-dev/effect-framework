#ifndef EFFECT_GRAPHICS_PIPELINE_BUILDER_H
#define EFFECT_GRAPHICS_PIPELINE_BUILDER_H

#include "pipeline.h"
#include "pipeline_descriptors.h"
#include "util_macros.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>
namespace effect::graphics {

// Designed to make it easier to create a gaming-oriented pipeline
class GraphicsPipelineBuilder {
  public:
    SETTER(uint32_t, viewport_count, count)
    SETTER(uint32_t, scissor_count, count)
    SETTER(float, rasterised_line_width, width)
    SETTER_EMPLACE(vk::DynamicState, dynamic_states, dynamic_state)
    SETTER(vk::SampleCountFlagBits, msaa_sample_count, samples)
    SETTER(vk::PipelineLayout, layout, layout)

    uint32_t viewport_count{0};
    uint32_t scissor_count{0};
    float rasterised_line_width{};
    std::vector<vk::DynamicState> dynamic_states{vk::DynamicState::eViewport,
                                                 vk::DynamicState::eScissor};
    vk::SampleCountFlagBits msaa_sample_count{0};
    vk::PipelineLayout layout;

    Pipeline build(VulkanHandles& handles);

  private:
    void init_vertex_state();
    void init_input_assembly();
    void init_tessellation_state();
    void init_viewport_state();
    void init_rasterisation_state();
    void init_dynamic_state();
    void init_multisample_state();
    void init_depth_stencil_state();
    void init_colour_blend_state();

    vk::PipelineVertexInputStateCreateInfo vertex_state{};
    vk::PipelineInputAssemblyStateCreateInfo input_assembly{};
    vk::PipelineTessellationStateCreateInfo tessellation_state{};
    vk::PipelineViewportStateCreateInfo viewport_state{};
    vk::PipelineRasterizationStateCreateInfo rasterisation_state{};
    vk::PipelineDynamicStateCreateInfo dynamic_state{};
    vk::PipelineMultisampleStateCreateInfo multisample_state{};
    vk::PipelineDepthStencilStateCreateInfo depth_stencil_state{};
    vk::PipelineColorBlendStateCreateInfo colour_blend_state{};

    std::vector<vk::VertexInputAttributeDescription>
        vertex_attribute_descriptions{};
    vk::VertexInputBindingDescription vertex_bindings_description{};
};

} // namespace effect::graphics

#endif
