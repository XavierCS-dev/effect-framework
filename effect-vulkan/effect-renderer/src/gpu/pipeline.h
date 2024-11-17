#ifndef EFFECT_PIPELINE_H
#define EFFECT_PIPELINE_H

// create a proper pipeline struct when trying to udnerstand the graphics
// pipeline

#include "vulkan/vulkan.hpp"
#include <array>
#include <utility>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

struct Pipeline {
    vk::Pipeline pipeline;
    vk::PipelineLayout pipeline_layout;
};

class PipelineBuilder {
  public:
    bool enable_colour_blending{false};
    std::vector<std::pair<vk::ShaderStageFlagBits, vk::ShaderModule>>
        shader_stages{};
    vk::PrimitiveTopology input_topology{vk::PrimitiveTopology::eTriangleList};
    vk::PolygonMode polygon_mode{vk::PolygonMode::eFill};
    vk::CullModeFlags cull_mode{vk::CullModeFlagBits::eFront};
    vk::FrontFace front_face{vk::FrontFace::eCounterClockwise};
    vk::Format colour_attachment_format{vk::Format::eR16G16B16A16Sfloat};
    vk::Format depth_format{vk::Format::eUndefined};
    bool enable_multisampling{false};
    bool enable_depth_testing{false};
    bool enable_blending{false};
    vk::Device device{nullptr};
    vk::PipelineLayout pipeline_layout{};

    PipelineBuilder &set_enable_colour_blending(bool enable);
    PipelineBuilder &add_shader_stage(vk::ShaderStageFlagBits shader_stage,
                                      vk::ShaderModule shader_module);
    PipelineBuilder &set_input_topology(vk::PrimitiveTopology topology);
    PipelineBuilder &set_polygon_mode(vk::PolygonMode mode);
    PipelineBuilder &set_cull_mode(vk::CullModeFlags mode);
    PipelineBuilder &set_front_face(vk::FrontFace face);
    PipelineBuilder &set_colour_attachment_format(vk::Format format);
    PipelineBuilder &set_depth_format(vk::Format format);
    PipelineBuilder &set_enable_multisampling(bool enable);
    PipelineBuilder &set_enable_depth_testing(bool enable);
    PipelineBuilder &set_enable_blending(bool enable);
    PipelineBuilder &set_device(vk::Device device);
    PipelineBuilder &set_pipeline_layout(vk::PipelineLayout layout);

    Pipeline build();

  private:
    const std::array<vk::DynamicState, 2> dynamic_states{
        vk::DynamicState::eViewport, vk::DynamicState::eScissor};

    std::vector<vk::PipelineShaderStageCreateInfo> shader_stage_infos{};
    vk::PipelineMultisampleStateCreateInfo multisample_state_create_info{};
    vk::PipelineColorBlendStateCreateInfo colour_blend_state_create_info{};
    vk::PipelineColorBlendAttachmentState colour_blend_attachment_state{};
    vk::PipelineDepthStencilStateCreateInfo depth_stencil_state_create_info{};
    vk::PipelineViewportStateCreateInfo viewport_state_create_info{};
    vk::PipelineVertexInputStateCreateInfo vertex_input_state_create_info{};
    vk::PipelineInputAssemblyStateCreateInfo input_assembly_state_create_info{};
    vk::PipelineRasterizationStateCreateInfo rasterisation_state_create_info{};
    vk::PipelineDynamicStateCreateInfo dynamic_state_create_info{};
    vk::PipelineRenderingCreateInfo rendering_create_info{};

    vk::PipelineShaderStageCreateInfo
    pipeline_shader_stage_create_info(vk::ShaderStageFlagBits stage,
                                      vk::ShaderModule module,
                                      const char *entry);

    void disable_multisampling();

    void
    disable_colour_blending(vk::PipelineColorBlendAttachmentState &attachment);

    void disable_blending();
    void enable_blending_additive();
    void enable_blending_alpha();

    void disable_depth_testing();

    void init_viewport_state_create_info();
    void init_vertex_input_state_create_info();
    void init_input_assembly_state_create_info();
    void init_rasterisation_state_create_info();
    void init_dynamic_state_create_info();
    void init_rendering_create_info();
};

} // namespace effect

#endif
