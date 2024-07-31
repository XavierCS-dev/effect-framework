#include "pipeline.h"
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

vk::PipelineMultisampleStateCreateInfo
PipelineBuilder::disable_multisampling() {
    return vk::PipelineMultisampleStateCreateInfo{}
        .setSampleShadingEnable(vk::False)
        .setRasterizationSamples(vk::SampleCountFlagBits::e1)
        .setMinSampleShading(1.0)
        .setPSampleMask(nullptr)
        .setAlphaToCoverageEnable(vk::False)
        .setAlphaToOneEnable(vk::False);
}

vk::PipelineColorBlendStateCreateInfo PipelineBuilder::disable_colour_blending(
    vk::PipelineColorBlendAttachmentState *attachment) {
    return vk::PipelineColorBlendStateCreateInfo{}
        .setLogicOpEnable(vk::False)
        .setLogicOp(vk::LogicOp::eCopy)
        .setAttachmentCount(1)
        .setPAttachments(attachment);
}

vk::PipelineColorBlendAttachmentState PipelineBuilder::disable_blending() {
    return vk::PipelineColorBlendAttachmentState{}
        .setColorWriteMask(
            vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG |
            vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA)
        .setBlendEnable(vk::False);
}

vk::PipelineDepthStencilStateCreateInfo
PipelineBuilder::disable_depth_testing() {
    return vk::PipelineDepthStencilStateCreateInfo{}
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

vk::PipelineLayout PipelineBuilder::create_pipeline_layout(vk::Device device) {
    auto info = vk::PipelineLayoutCreateInfo{}
                    .setSetLayoutCount(0)
                    .setPushConstantRangeCount(0);
    return device.createPipelineLayout(info);
}

Pipeline PipelineBuilder::build() {
    if (device == nullptr) {
        std::println("Error (PipelineBuilder::Build()): device uninitialised");
        std::abort();
    }

    auto viewport_state = vk::PipelineViewportStateCreateInfo{}
                              .setViewportCount(1)
                              .setScissorCount(1);
    auto colour_blend_attachment = disable_blending();
    auto colour_blending = disable_colour_blending(&colour_blend_attachment);
    auto vertex_input_info = vk::PipelineVertexInputStateCreateInfo{};
    for (auto item : shader_stages) {
        shader_stage_infos.push_back(
            pipeline_shader_stage_create_info(item.first, item.second, "main"));
    }
    auto input_assembly = vk::PipelineInputAssemblyStateCreateInfo{}
                              .setTopology(input_topology)
                              .setPrimitiveRestartEnable(vk::False);
    auto rasterisation_state = vk::PipelineRasterizationStateCreateInfo{}
                                   .setPolygonMode(polygon_mode)
                                   .setLineWidth(1)
                                   .setCullMode(cull_mode)
                                   .setFrontFace(front_face);
    auto multi_sampling_state = disable_multisampling();
    auto depth_state = disable_depth_testing();
    auto state = {vk::DynamicState::eViewport, vk::DynamicState::eScissor};
    auto dynamic_info = vk::PipelineDynamicStateCreateInfo{}
                            .setDynamicStates(state)
                            .setDynamicStateCount(2);
    auto pipeline_layout = create_pipeline_layout(device);
    auto rendering_info =
        vk::PipelineRenderingCreateInfo{}
            .setColorAttachmentCount(1)
            .setColorAttachmentFormats(colour_attachment_format)
            .setDepthAttachmentFormat(depth_format);
    auto pipeline_info = vk::GraphicsPipelineCreateInfo{}
                             .setStageCount(shader_stage_infos.size())
                             .setStages(shader_stage_infos)
                             .setPVertexInputState(&vertex_input_info)
                             .setPInputAssemblyState(&input_assembly)
                             .setPViewportState(&viewport_state)
                             .setPRasterizationState(&rasterisation_state)
                             .setPMultisampleState(&multi_sampling_state)
                             .setPColorBlendState(&colour_blending)
                             .setPDepthStencilState(&depth_state)
                             .setLayout(pipeline_layout)
                             .setPDynamicState(&dynamic_info);
    auto pipeline = device.createGraphicsPipeline(nullptr, pipeline_info).value;
    return Pipeline{pipeline};
}

} // namespace effect
