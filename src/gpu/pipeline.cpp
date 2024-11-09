#include "pipeline.h"
#include "util.h"
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {
PipelineBuilder &PipelineBuilder::set_enable_colour_blending(bool enable) {
    this->enable_colour_blending = enable;
    return *this;
}

PipelineBuilder &
PipelineBuilder::add_shader_stage(vk::ShaderStageFlagBits shader_stage,
                                  vk::ShaderModule shader_module) {
    this->shader_stages.push_back(std::pair{shader_stage, shader_module});
    return *this;
}

PipelineBuilder &
PipelineBuilder::set_input_topology(vk::PrimitiveTopology topology) {
    this->input_topology = topology;
    return *this;
}

PipelineBuilder &PipelineBuilder::set_polygon_mode(vk::PolygonMode mode) {
    this->polygon_mode = mode;
    return *this;
}

PipelineBuilder &PipelineBuilder::set_cull_mode(vk::CullModeFlags mode) {
    this->cull_mode = mode;
    return *this;
}

PipelineBuilder &PipelineBuilder::set_front_face(vk::FrontFace face) {
    this->front_face = face;
    return *this;
}

PipelineBuilder &
PipelineBuilder::set_colour_attachment_format(vk::Format format) {
    this->colour_attachment_format = format;
    return *this;
}

PipelineBuilder &PipelineBuilder::set_depth_format(vk::Format format) {
    this->depth_format = format;
    return *this;
}

PipelineBuilder &PipelineBuilder::set_enable_multisampling(bool enable) {
    this->enable_multisampling = enable;
    return *this;
}

PipelineBuilder &PipelineBuilder::set_enable_depth_testing(bool enable) {
    this->enable_depth_testing = enable;
    return *this;
}

PipelineBuilder &PipelineBuilder::set_enable_blending(bool enable) {
    this->enable_blending = enable;
    return *this;
}

PipelineBuilder &PipelineBuilder::set_device(vk::Device device) {
    this->device = device;
    return *this;
}

vk::PipelineShaderStageCreateInfo
PipelineBuilder::pipeline_shader_stage_create_info(
    vk::ShaderStageFlagBits stage, vk::ShaderModule module, const char *entry) {
    return vk::PipelineShaderStageCreateInfo{}
        .setStage(stage)
        .setModule(module)
        .setPName(entry);
}

PipelineBuilder &
PipelineBuilder::set_pipeline_layout(vk::PipelineLayout layout) {
    pipeline_layout = layout;
    return *this;
}

void PipelineBuilder::disable_multisampling() {
    multisample_state_create_info =
        vk::PipelineMultisampleStateCreateInfo{}
            .setSampleShadingEnable(vk::False)
            .setRasterizationSamples(vk::SampleCountFlagBits::e1)
            .setMinSampleShading(1.0)
            .setPSampleMask(nullptr)
            .setAlphaToCoverageEnable(vk::False)
            .setAlphaToOneEnable(vk::False);
}

void PipelineBuilder::disable_colour_blending(
    vk::PipelineColorBlendAttachmentState &attachment) {
    colour_blend_state_create_info = vk::PipelineColorBlendStateCreateInfo{}
                                         .setLogicOpEnable(vk::False)
                                         .setLogicOp(vk::LogicOp::eCopy)
                                         .setAttachmentCount(1)
                                         .setPAttachments(&attachment);
}

void PipelineBuilder::disable_blending() {
    colour_blend_attachment_state =
        vk::PipelineColorBlendAttachmentState{}
            .setColorWriteMask(vk::ColorComponentFlagBits::eR |
                               vk::ColorComponentFlagBits::eG |
                               vk::ColorComponentFlagBits::eB |
                               vk::ColorComponentFlagBits::eA)
            .setBlendEnable(vk::False);
}

void PipelineBuilder::enable_blending_additive() {
    colour_blend_attachment_state =
        vk::PipelineColorBlendAttachmentState{}
            .setColorWriteMask(vk::ColorComponentFlagBits::eR |
                               vk::ColorComponentFlagBits::eG |
                               vk::ColorComponentFlagBits::eB |
                               vk::ColorComponentFlagBits::eA)
            .setBlendEnable(true)
            .setSrcColorBlendFactor(vk::BlendFactor::eSrcAlpha)
            .setDstColorBlendFactor(vk::BlendFactor::eOne)
            .setColorBlendOp(vk::BlendOp::eAdd)
            .setSrcAlphaBlendFactor(vk::BlendFactor::eOne)
            .setDstAlphaBlendFactor(vk::BlendFactor::eZero)
            .setAlphaBlendOp(vk::BlendOp::eAdd);
}

void PipelineBuilder::enable_blending_alpha() {
    colour_blend_attachment_state =
        vk::PipelineColorBlendAttachmentState{}
            .setColorWriteMask(vk::ColorComponentFlagBits::eR |
                               vk::ColorComponentFlagBits::eG |
                               vk::ColorComponentFlagBits::eB |
                               vk::ColorComponentFlagBits::eA)
            .setBlendEnable(true)
            .setSrcColorBlendFactor(vk::BlendFactor::eSrcAlpha)
            .setDstColorBlendFactor(vk::BlendFactor::eOneMinusSrcAlpha)
            .setColorBlendOp(vk::BlendOp::eAdd)
            .setSrcAlphaBlendFactor(vk::BlendFactor::eOne)
            .setDstAlphaBlendFactor(vk::BlendFactor::eZero)
            .setAlphaBlendOp(vk::BlendOp::eAdd);
}

void PipelineBuilder::disable_depth_testing() {
    depth_stencil_state_create_info =
        vk::PipelineDepthStencilStateCreateInfo{}
            .setDepthTestEnable(vk::False)
            .setDepthWriteEnable(vk::False)
            .setDepthCompareOp(vk::CompareOp::eNever)
            .setDepthBoundsTestEnable(vk::False)
            .setStencilTestEnable(vk::False)
            .setFront({})
            .setBack({})
            .setMinDepthBounds(0)
            .setMaxDepthBounds(1);
}

void PipelineBuilder::init_viewport_state_create_info() {
    viewport_state_create_info = vk::PipelineViewportStateCreateInfo{}
                                     .setViewportCount(1)
                                     .setScissorCount(1);
}
void PipelineBuilder::init_vertex_input_state_create_info() {
    vertex_input_state_create_info = vk::PipelineVertexInputStateCreateInfo{};
}
void PipelineBuilder::init_input_assembly_state_create_info() {
    input_assembly_state_create_info =
        vk::PipelineInputAssemblyStateCreateInfo{}
            .setTopology(input_topology)
            .setPrimitiveRestartEnable(vk::False);
}
void PipelineBuilder::init_rasterisation_state_create_info() {
    rasterisation_state_create_info = vk::PipelineRasterizationStateCreateInfo{}
                                          .setPolygonMode(polygon_mode)
                                          .setLineWidth(1)
                                          .setCullMode(cull_mode)
                                          .setFrontFace(front_face);
}
void PipelineBuilder::init_dynamic_state_create_info() {
    dynamic_state_create_info = vk::PipelineDynamicStateCreateInfo{}
                                    .setDynamicStates(dynamic_states)
                                    .setDynamicStateCount(2);
}
void PipelineBuilder::init_rendering_create_info() {
    rendering_create_info =
        vk::PipelineRenderingCreateInfo{}
            .setColorAttachmentCount(1)
            .setColorAttachmentFormats(colour_attachment_format)
            .setDepthAttachmentFormat(depth_format);
}

Pipeline PipelineBuilder::build() {
    if (device == nullptr) {
        std::println("Error (PipelineBuilder::Build()): device uninitialised");
        std::abort();
    }
    init_viewport_state_create_info();
    init_vertex_input_state_create_info();
    for (auto item : shader_stages) {
        shader_stage_infos.push_back(
            pipeline_shader_stage_create_info(item.first, item.second, "main"));
    }
    init_input_assembly_state_create_info();
    init_rasterisation_state_create_info();
    init_dynamic_state_create_info();
    init_rendering_create_info();

    disable_multisampling();
    if (enable_blending) {
        enable_blending_additive();
    } else {
        disable_blending();
    }
    disable_colour_blending(colour_blend_attachment_state);
    disable_depth_testing();

    auto pipeline_info =
        vk::GraphicsPipelineCreateInfo{}
            .setStages(shader_stage_infos)
            .setStageCount(shader_stage_infos.size())
            .setPViewportState(&viewport_state_create_info)
            .setPVertexInputState(&vertex_input_state_create_info)
            .setPInputAssemblyState(&input_assembly_state_create_info)
            .setPRasterizationState(&rasterisation_state_create_info)
            .setPMultisampleState(&multisample_state_create_info)
            .setPColorBlendState(&colour_blend_state_create_info)
            .setPDepthStencilState(&depth_stencil_state_create_info)
            .setLayout(pipeline_layout)
            .setPDynamicState(&dynamic_state_create_info)
            .setPNext(&rendering_create_info);
    auto pipeline = device.createGraphicsPipeline(nullptr, pipeline_info);
    util::check_error(pipeline.result, "PipelineBuilder::Build()");
    return Pipeline{.pipeline = pipeline.value,
                    .pipeline_layout = pipeline_layout};
}

} // namespace effect
