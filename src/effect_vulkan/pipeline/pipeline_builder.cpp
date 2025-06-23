#include "effect_vulkan/pipeline/pipeline_builder.h"
#include "effect/descriptors/pipeline_descriptors.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include "effect_vulkan/pipeline/shader_builder.h"
#include "effect_vulkan/util/util.h"
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

vk::PipelineRasterizationStateCreateInfo
rasterisation_state_info(effect::PipelineDesc desc) {
    return vk::PipelineRasterizationStateCreateInfo{}
        .setDepthBiasEnable(false)
        .setDepthClampEnable(false)
        .setRasterizerDiscardEnable(false)
        .setPolygonMode(effect::api::vulkan::as_vulkan(desc.polygon_mode))
        .setCullMode(vk::CullModeFlagBits::eBack)
        .setFrontFace(effect::api::vulkan::as_vulkan(desc.front_face))
        .setLineWidth(1.0);
}

Pipeline PipelineBuilder::build(vk::Device device) {

    std::vector<vk::PipelineShaderStageCreateInfo> shader_stage_infos{};
    for (auto stage_desc : desc.shaders) {
        auto shader_module = ShaderBuilder{}.set_desc(stage_desc).build(device);
        shader_stage_infos.emplace_back(
            vk::PipelineShaderStageCreateInfo{}
                .setStage(effect::api::vulkan::as_vulkan(stage_desc.stage))
                .setPName(stage_desc.entry_point.c_str())
                .setModule(shader_module));
    }

    // Used when vertex buffers are provided, for the moment, triangle vertices
    // will be in the shader
    auto vertex_input_state = vk::PipelineVertexInputStateCreateInfo{};
    auto input_assembly = vk::PipelineInputAssemblyStateCreateInfo{};
    auto colour_blend = vk::PipelineColorBlendStateCreateInfo{};

    std::vector<vk::DynamicState> dynamic_states = {vk::DynamicState::eViewport,
                                                    vk::DynamicState::eScissor};
    auto dynamic_state =
        vk::PipelineDynamicStateCreateInfo{}.setDynamicStates(dynamic_states);

    // Will never use this
    auto tessellation = vk::PipelineTessellationStateCreateInfo{};

    // Dynamic state, so set to default
    auto viewport = vk::PipelineViewportStateCreateInfo{};

    auto rasterisation_state = rasterisation_state_info(desc);

    // Not using for now
    auto multisample = vk::PipelineMultisampleStateCreateInfo{};
    auto depth_stencil = vk::PipelineDepthStencilStateCreateInfo{};

    // Not passing anything to the shaders for now
    auto pipeline_layout =
        device.createPipelineLayout(vk::PipelineLayoutCreateInfo{});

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
            .setLayout(pipeline_layout);
    auto pipelines_res =
        device.createGraphicsPipelines(nullptr, graphics_pipeline_info);
    effect::api::vulkan::check_result(pipelines_res.result,
                                      "PipelineBuilder::build()", true);
    auto pipeline = pipelines_res.value[0];
    for (auto info : shader_stage_infos) {
        device.destroyShaderModule(info.module);
    }
    return Pipeline{pipeline, pipeline_layout, device};
}
