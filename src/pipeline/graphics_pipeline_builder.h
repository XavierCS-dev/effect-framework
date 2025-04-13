#ifndef EFFECT_GRAPHICS_PIPELINE_BUILDER_H
#define EFFECT_GRAPHICS_PIPELINE_BUILDER_H

#include "pipeline.h"
#include "pipeline_descriptors.h"
#include "renderer_descriptors.h"
#include "util_macros.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
namespace effect {

// Designed to make it easier to create a gaming-oriented pipeline
class GraphicsPipelineBuilder {
  public:
    Pipeline build(VulkanHandles& handles);

    SETTER(vk::Format, colour_attachment_format, format)
    SETTER(vk::Format, depth_attachment_format, format)
    SETTER_EMPLACE(vk::PipelineShaderStageCreateInfo, shader_stages,
                   shader_stage)
    SETTER(vk::PrimitiveTopology, primitive_topology, topology)
    SETTER(vk::PolygonMode, polygon_mode, mode)
    SETTER(BlendMode, blend_mode, blend_mode)
    SETTER(vk::PipelineLayout, pipeline_layout, layout)

    vk::Format colour_attachment_format{};
    vk::Format depth_attachment_format{};
    std::vector<vk::DynamicState> dynamic_states{vk::DynamicState::eViewport,
                                                 vk::DynamicState::eScissor};
    std::vector<vk::PipelineShaderStageCreateInfo> shader_stages{};
    vk::PrimitiveTopology primitive_topology{
        vk::PrimitiveTopology::eTriangleList};
    vk::PolygonMode polygon_mode{vk::PolygonMode::eFill};
    BlendMode blend_mode{BlendMode::ALPHA};
    vk::PipelineLayout pipeline_layout{nullptr};

  private:
    void init_input_assembly();
    void init_rasterisation_state();
    void init_dynamic_state();
    void init_multisample_state();
    void init_depth_stencil_state();
    void init_colour_blend_state();
    void init_colour_blend_attachment();
    void init_rendering();

    vk::PipelineInputAssemblyStateCreateInfo m_input_assembly{};
    vk::PipelineViewportStateCreateInfo m_viewport_state{};
    vk::PipelineRasterizationStateCreateInfo m_rasterisation_state{};
    vk::PipelineDynamicStateCreateInfo m_dynamic_state{};
    vk::PipelineMultisampleStateCreateInfo m_multisample_state{};
    vk::PipelineDepthStencilStateCreateInfo m_depth_stencil_state{};
    vk::PipelineColorBlendStateCreateInfo m_colour_blend_state{};
    vk::PipelineColorBlendAttachmentState m_attachment_state{};
    vk::PipelineRenderingCreateInfo m_rendering_info{};
};

} // namespace effect

#endif
