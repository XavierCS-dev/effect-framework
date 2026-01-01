#include "effect/debug/logger.h"
#include "effect/util/util.h"
#include "effect_vulkan/pipeline/graphics_pipeline_builder.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include "effect_vulkan/pipeline/push_constants.h"
#include "effect_vulkan/util/util.h"
#include <cstdlib>
#include <iostream>
#include <print>
#include <source_location>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

Pipeline
GraphicsPipelineBuilder::m_build_post_process_pipeline(const Device& device) {
    auto layout_info = vk::PipelineLayoutCreateInfo{}.setSetLayouts(layouts);
    layout_info.setPushConstantRangeCount(0);
    auto pipeline_layout = device.device().createPipelineLayout(layout_info);

    std::vector<vk::PipelineShaderStageCreateInfo> shader_stage_infos{};
    std::vector<vk::ShaderModule> modules{};
    for (auto& shader_stage : shaders) {
        auto shader_data = effect::util::as_bytes(shader_stage.path);
        auto module_info = vk::ShaderModuleCreateInfo{}.setCode(shader_data);
        auto module = device.device().createShaderModule(module_info);
        modules.emplace_back(module);
        auto shader_info = vk::PipelineShaderStageCreateInfo{}
                               .setModule(module)
                               .setStage(shader_stage.stage)
                               .setPName(shader_stage.entry_point.c_str());
        shader_stage_infos.emplace_back(shader_info);
    }

    auto vertex_input_state_info = vk::PipelineVertexInputStateCreateInfo{};
    auto input_assembly_state_info =
        vk::PipelineInputAssemblyStateCreateInfo{}.setTopology(
            vk::PrimitiveTopology::eTriangleList);
    auto viewport_state_info = vk::PipelineViewportStateCreateInfo{}
                                   .setViewportCount(1)
                                   .setScissorCount(1);
    auto rasterisation_state_info =
        vk::PipelineRasterizationStateCreateInfo{}
            .setFrontFace(vk::FrontFace::eCounterClockwise)
            .setCullMode(vk::CullModeFlagBits::eBack)
            .setPolygonMode(vk::PolygonMode::eFill)
            .setDepthBiasEnable(false)
            .setDepthClampEnable(false)
            .setLineWidth(1.0);

    vk::PipelineDepthStencilStateCreateInfo depth_stencil_state;
    depth_stencil_state = vk::PipelineDepthStencilStateCreateInfo{};

    auto multisample_state_info =
        vk::PipelineMultisampleStateCreateInfo{}
            .setSampleShadingEnable(false)
            .setRasterizationSamples(vk::SampleCountFlagBits::e1);

    // Enable alpha blending
    auto colour_blend_attachment_state =
        vk::PipelineColorBlendAttachmentState{}
            .setBlendEnable(true)
            .setSrcColorBlendFactor(vk::BlendFactor::eSrcAlpha)
            .setDstColorBlendFactor(vk::BlendFactor::eOneMinusSrcAlpha)
            .setColorBlendOp(vk::BlendOp::eAdd)
            .setSrcAlphaBlendFactor(vk::BlendFactor::eOne)
            .setDstAlphaBlendFactor(vk::BlendFactor::eZero)
            .setAlphaBlendOp(vk::BlendOp::eAdd)
            .setColorWriteMask(vk::ColorComponentFlagBits::eR |
                               vk::ColorComponentFlagBits::eG |
                               vk::ColorComponentFlagBits::eB |
                               vk::ColorComponentFlagBits::eA);
    auto colour_blend_state_info =
        vk::PipelineColorBlendStateCreateInfo{}
            .setLogicOpEnable(true)
            .setLogicOp(vk::LogicOp::eCopy)
            .setAttachments(colour_blend_attachment_state);
    std::vector<vk::DynamicState> dynamic_states{vk::DynamicState::eViewport,
                                                 vk::DynamicState::eScissor};
    auto dynamic_state_info =
        vk::PipelineDynamicStateCreateInfo{}.setDynamicStates(dynamic_states);

    auto pipeline_rendering_info =
        vk::PipelineRenderingCreateInfo{}
            .setColorAttachmentCount(1)
            .setColorAttachmentFormats(out_attachment_format)
            .setDepthAttachmentFormat(vk::Format::eD32Sfloat);

    auto pipeline_info = vk::GraphicsPipelineCreateInfo{}
                             .setStages(shader_stage_infos)
                             .setPVertexInputState(&vertex_input_state_info)
                             .setPInputAssemblyState(&input_assembly_state_info)
                             .setPTessellationState(nullptr)
                             .setPViewportState(&viewport_state_info)
                             .setPRasterizationState(&rasterisation_state_info)
                             .setPMultisampleState(&multisample_state_info)
                             .setPDepthStencilState(&depth_stencil_state)
                             .setPColorBlendState(&colour_blend_state_info)
                             .setPDynamicState(&dynamic_state_info)
                             .setLayout(pipeline_layout)
                             .setPNext(&pipeline_rendering_info);

    auto [res, pipelines] =
        device.device().createGraphicsPipelines(nullptr, pipeline_info);
    api::vulkan::check_result(res, std::source_location::current(), true);

    for (auto module : modules) {
        device.device().destroyShaderModule(module);
    }

    return Pipeline{pipelines.back(), pipeline_layout};
}
Pipeline GraphicsPipelineBuilder::m_build_draw_pipeline(const Device& device) {
    auto layout_info = vk::PipelineLayoutCreateInfo{}.setSetLayouts(layouts);
    std::vector<vk::PushConstantRange> push_ranges{};
    push_ranges.push_back(vk::PushConstantRange{}
                              .setOffset(0)
                              .setSize(sizeof(VertexPushConstants))
                              .setStageFlags(vk::ShaderStageFlagBits::eVertex));
    push_ranges.push_back(
        vk::PushConstantRange{}
            .setOffset(sizeof(VertexPushConstants))
            .setSize(sizeof(FragmentPushConstants))
            .setStageFlags(vk::ShaderStageFlagBits::eFragment));
    layout_info = layout_info.setPushConstantRanges(push_ranges);

    auto pipeline_layout = device.device().createPipelineLayout(layout_info);

    std::vector<vk::PipelineShaderStageCreateInfo> shader_stage_infos{};
    std::vector<vk::ShaderModule> modules{};
    for (auto& shader_stage : shaders) {
        auto shader_data = effect::util::as_bytes(shader_stage.path);
        auto module_info = vk::ShaderModuleCreateInfo{}.setCode(shader_data);
        auto module = device.device().createShaderModule(module_info);
        modules.emplace_back(module);
        auto shader_info = vk::PipelineShaderStageCreateInfo{}
                               .setModule(module)
                               .setStage(shader_stage.stage)
                               .setPName(shader_stage.entry_point.c_str());
        shader_stage_infos.emplace_back(shader_info);
    }

    auto vertex_input_state_info = vk::PipelineVertexInputStateCreateInfo{};
    auto input_assembly_state_info =
        vk::PipelineInputAssemblyStateCreateInfo{}.setTopology(
            vk::PrimitiveTopology::eTriangleList);
    auto viewport_state_info = vk::PipelineViewportStateCreateInfo{}
                                   .setViewportCount(1)
                                   .setScissorCount(1);
    auto rasterisation_state_info =
        vk::PipelineRasterizationStateCreateInfo{}
            .setFrontFace(vk::FrontFace::eCounterClockwise)
            .setCullMode(vk::CullModeFlagBits::eBack)
            .setPolygonMode(vk::PolygonMode::eFill)
            .setDepthBiasEnable(false)
            .setDepthClampEnable(false)
            .setLineWidth(1.0);

    vk::PipelineDepthStencilStateCreateInfo depth_stencil_state;
    depth_stencil_state = vk::PipelineDepthStencilStateCreateInfo{}
                              .setDepthTestEnable(true)
                              .setDepthWriteEnable(true)
                              .setDepthCompareOp(vk::CompareOp::eGreaterOrEqual)
                              .setDepthBoundsTestEnable(false)
                              .setStencilTestEnable(false)
                              .setMinDepthBounds(0.0)
                              .setMaxDepthBounds(1.0);

    auto multisample_state_info =
        vk::PipelineMultisampleStateCreateInfo{}
            .setSampleShadingEnable(false)
            .setRasterizationSamples(vk::SampleCountFlagBits::e1);

    // Enable alpha blending
    auto colour_blend_attachment_state =
        vk::PipelineColorBlendAttachmentState{}
            .setBlendEnable(true)
            .setSrcColorBlendFactor(vk::BlendFactor::eSrcAlpha)
            .setDstColorBlendFactor(vk::BlendFactor::eOneMinusSrcAlpha)
            .setColorBlendOp(vk::BlendOp::eAdd)
            .setSrcAlphaBlendFactor(vk::BlendFactor::eOne)
            .setDstAlphaBlendFactor(vk::BlendFactor::eZero)
            .setAlphaBlendOp(vk::BlendOp::eAdd)
            .setColorWriteMask(vk::ColorComponentFlagBits::eR |
                               vk::ColorComponentFlagBits::eG |
                               vk::ColorComponentFlagBits::eB |
                               vk::ColorComponentFlagBits::eA);
    auto colour_blend_state_info =
        vk::PipelineColorBlendStateCreateInfo{}
            .setLogicOpEnable(true)
            .setLogicOp(vk::LogicOp::eCopy)
            .setAttachments(colour_blend_attachment_state);
    std::vector<vk::DynamicState> dynamic_states{vk::DynamicState::eViewport,
                                                 vk::DynamicState::eScissor};
    auto dynamic_state_info =
        vk::PipelineDynamicStateCreateInfo{}.setDynamicStates(dynamic_states);

    auto pipeline_rendering_info =
        vk::PipelineRenderingCreateInfo{}
            .setColorAttachmentCount(1)
            .setColorAttachmentFormats(out_attachment_format)
            .setDepthAttachmentFormat(vk::Format::eD32Sfloat);

    auto pipeline_info = vk::GraphicsPipelineCreateInfo{}
                             .setStages(shader_stage_infos)
                             .setPVertexInputState(&vertex_input_state_info)
                             .setPInputAssemblyState(&input_assembly_state_info)
                             .setPTessellationState(nullptr)
                             .setPViewportState(&viewport_state_info)
                             .setPRasterizationState(&rasterisation_state_info)
                             .setPMultisampleState(&multisample_state_info)
                             .setPDepthStencilState(&depth_stencil_state)
                             .setPColorBlendState(&colour_blend_state_info)
                             .setPDynamicState(&dynamic_state_info)
                             .setLayout(pipeline_layout)
                             .setPNext(&pipeline_rendering_info);

    auto [res, pipelines] =
        device.device().createGraphicsPipelines(nullptr, pipeline_info);
    api::vulkan::check_result(res, std::source_location::current(), true);

    for (auto module : modules) {
        device.device().destroyShaderModule(module);
    }

    return Pipeline{pipelines.back(), pipeline_layout};
}

Pipeline GraphicsPipelineBuilder::build(const Device& device) {
    switch (pipeline_type) {
    case GraphicsPipelineType::eDraw:
        return m_build_draw_pipeline(device);
        break;
    case GraphicsPipelineType::ePostProcess:
        return m_build_post_process_pipeline(device);
        break;
    default:
        effect::log_err(std::format("Invalid pipeline type: {}",
                                    static_cast<uint32_t>(pipeline_type)),
                        std::source_location::current(), true);
    }
}
