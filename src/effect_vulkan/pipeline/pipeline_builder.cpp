#include "effect_vulkan/pipeline/pipeline_builder.h"
#include "effect/descriptors/descriptors.h"
#include "effect/descriptors/pipeline_descriptors.h"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include "effect_vulkan/pipeline/shader_builder.h"
#include "effect_vulkan/util/util.h"
#include <cstring>
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

vk::PipelineRasterizationStateCreateInfo
rasterisation_state_info(effect::GraphicsPipelineDesc desc) {
    return vk::PipelineRasterizationStateCreateInfo{}
        .setPolygonMode(effect::api::vulkan::as_vulkan(desc.polygon_mode))
        .setCullMode(vk::CullModeFlagBits::eBack)
        .setFrontFace(effect::api::vulkan::as_vulkan(desc.front_face))
        .setLineWidth(1.0);
}

Pipeline GraphicsPipelineBuilder::build(vk::Device device) {

    std::vector<vk::PipelineShaderStageCreateInfo> shader_stage_infos{};
    std::vector<char*> names{};
    for (auto stage_desc : desc.shaders) {
        names.emplace_back(strdup(stage_desc.entry_point.c_str()));
        auto shader_module = ShaderBuilder{}.set_desc(stage_desc).build(device);
        shader_stage_infos.emplace_back(
            vk::PipelineShaderStageCreateInfo{}
                .setStage(effect::api::vulkan::as_vulkan(stage_desc.stage))
                .setPName(names.back())
                .setModule(shader_module));
    }

    // Used when vertex buffers are provided, for the moment, triangle vertices
    // will be in the shader
    auto vertex_input_state = vk::PipelineVertexInputStateCreateInfo{};
    auto input_assembly = vk::PipelineInputAssemblyStateCreateInfo{}
                              .setTopology(effect::api::vulkan::as_vulkan(
                                  desc.primitive_topology))
                              .setPrimitiveRestartEnable(false);
    auto attachment_state =
        vk::PipelineColorBlendAttachmentState{}
            .setBlendEnable(false)
            .setColorWriteMask(vk::ColorComponentFlagBits::eR |
                               vk::ColorComponentFlagBits::eG |
                               vk::ColorComponentFlagBits::eB |
                               vk::ColorComponentFlagBits::eA);
    auto colour_blend = vk::PipelineColorBlendStateCreateInfo{}
                            .setLogicOpEnable(false)
                            .setLogicOp(vk::LogicOp::eCopy)
                            .setAttachments(attachment_state);

    std::vector<vk::DynamicState> dynamic_states = {vk::DynamicState::eViewport,
                                                    vk::DynamicState::eScissor};
    auto dynamic_state =
        vk::PipelineDynamicStateCreateInfo{}.setDynamicStates(dynamic_states);

    // Will never use this
    auto tessellation = vk::PipelineTessellationStateCreateInfo{};

    // Dynamic state, so set to default
    auto viewport = vk::PipelineViewportStateCreateInfo{}
                        .setViewportCount(1)
                        .setScissorCount(1);

    auto rasterisation_state = rasterisation_state_info(desc);

    // Not using for now
    auto multisample = vk::PipelineMultisampleStateCreateInfo{}
                           .setSampleShadingEnable(false)
                           .setRasterizationSamples(vk::SampleCountFlagBits::e1)
                           .setMinSampleShading(1)
                           .setPSampleMask(nullptr)
                           .setAlphaToCoverageEnable(false)
                           .setAlphaToOneEnable(false);
    auto depth_stencil = vk::PipelineDepthStencilStateCreateInfo{}
                             .setDepthTestEnable(false)
                             .setDepthWriteEnable(false)
                             .setDepthCompareOp(vk::CompareOp::eNever)
                             .setDepthBoundsTestEnable(false)
                             .setStencilTestEnable(false)
                             .setMinDepthBounds(0.0)
                             .setMaxDepthBounds(1.0);

    auto colour_format = vk::Format::eB8G8R8A8Srgb;
    auto rendering_info = vk::PipelineRenderingCreateInfo{}
                              .setColorAttachmentCount(1)
                              .setColorAttachmentFormats(colour_format);

    auto pipeline_layout_info =
        vk::PipelineLayoutCreateInfo{}.setSetLayouts(descriptor_layouts);
    // Not passing anything to the shaders for now
    auto pipeline_layout = device.createPipelineLayout(pipeline_layout_info);

    auto graphics_pipeline_info =
        vk::GraphicsPipelineCreateInfo{}
            .setStages(shader_stage_infos)
            .setPVertexInputState(&vertex_input_state)
            .setPInputAssemblyState(&input_assembly)
            .setPColorBlendState(&colour_blend)
            .setPDynamicState(&dynamic_state)
            .setPTessellationState(&tessellation)
            .setPViewportState(&viewport)
            .setPRasterizationState(&rasterisation_state)
            .setPMultisampleState(&multisample)
            .setPDepthStencilState(&depth_stencil)
            .setLayout(pipeline_layout)
            .setPNext(&rendering_info);
    auto pipelines_res =
        device.createGraphicsPipelines(nullptr, graphics_pipeline_info);
    effect::api::vulkan::check_result(pipelines_res.result,
                                      "PipelineBuilder::build()", true);
    auto pipeline = pipelines_res.value[0];
    for (auto info : shader_stage_infos) {
        device.destroyShaderModule(info.module);
    }
    for (auto name : names) {
        delete name;
    }

    return Pipeline{pipeline, pipeline_layout, device};
}
