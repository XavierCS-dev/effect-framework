#ifndef EFFECT_PIPELINE_H
#define EFFECT_PIPELINE_H

// create a proper pipeline struct when trying to udnerstand the graphics
// pipeline

#include "vulkan/vulkan.hpp"
#include <utility>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

struct Pipeline {
    vk::Pipeline pipeline;
};

class PipelineBuilder {
  public:
    bool enable_colour_blending{false};
    std::vector<vk::PipelineShaderStageCreateInfo> shader_stage_infos{};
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

    Pipeline build();

  private:
    vk::PipelineShaderStageCreateInfo
    pipeline_shader_stage_create_info(vk::ShaderStageFlagBits stage,
                                      vk::ShaderModule module,
                                      const char *entry);

    vk::PipelineMultisampleStateCreateInfo disable_multisampling();

    vk::PipelineColorBlendStateCreateInfo
    disable_colour_blending(vk::PipelineColorBlendAttachmentState *attachment);

    vk::PipelineColorBlendAttachmentState disable_blending();

    vk::PipelineDepthStencilStateCreateInfo disable_depth_testing();

    vk::PipelineLayout create_pipeline_layout(vk::Device device);
};

} // namespace effect

#endif
