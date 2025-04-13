#include "graphics_pipeline_builder.h"
#include "pipeline.h"
#include "pipeline_builder.h"
#include "renderer_descriptors.h"
#include "util.h"
#include "vertex.h"
#include "vulkan_handles.h"
#include <memory>
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

Pipeline GraphicsPipelineBuilder::build(VulkanHandles& handles) {
    auto viewport_state = vk::PipelineViewportStateCreateInfo{}
                              .setViewportCount(1)
                              .setScissorCount(1);
    auto tessellation_state = vk::PipelineTessellationStateCreateInfo{};
    auto vertex_state = vk::PipelineVertexInputStateCreateInfo{};
    this->init_colour_blend_attachment();
    this->init_colour_blend_state();
    this->init_rendering();
    this->init_dynamic_state();
    this->init_input_assembly();
    this->init_rasterisation_state();
    this->init_multisample_state();
    this->init_depth_stencil_state();

    auto pipeline_info =
        vk::GraphicsPipelineCreateInfo{}
            .setStages(this->shader_stages)
            .setPVertexInputState(&vertex_state)
            .setPInputAssemblyState(&this->m_input_assembly)
            .setPTessellationState(&tessellation_state)
            .setPViewportState(&viewport_state)
            .setPRasterizationState(&this->m_rasterisation_state)
            .setPMultisampleState(&this->m_multisample_state)
            .setPDepthStencilState(&this->m_depth_stencil_state)
            .setPColorBlendState(&this->m_colour_blend_state)
            .setPDynamicState(&this->m_dynamic_state)
            .setLayout(this->pipeline_layout)
            .setRenderPass(nullptr)
            .setSubpass(0)
            .setBasePipelineHandle(nullptr)
            .setBasePipelineIndex(0)
            .setPNext(&this->m_rendering_info);
    auto pipeline_result =
        handles.device.createGraphicsPipeline(nullptr, pipeline_info);
    util::check_error(pipeline_result.result,
                      "GraphicsPipelineBuilder::build()");
    return {pipeline_result.value, this->pipeline_layout};
}

void GraphicsPipelineBuilder::init_colour_blend_attachment() {
    this->m_attachment_state =
        vk::PipelineColorBlendAttachmentState{}
            .setColorWriteMask(vk::ColorComponentFlagBits::eR |
                               vk::ColorComponentFlagBits::eG |
                               vk::ColorComponentFlagBits::eB |
                               vk::ColorComponentFlagBits::eA)
            .setBlendEnable(false);
    if (this->blend_mode == BlendMode::ADDITIVE) {
        this->m_attachment_state.setBlendEnable(true)
            .setSrcAlphaBlendFactor(vk::BlendFactor::eOne)
            .setDstAlphaBlendFactor(vk::BlendFactor::eZero)
            .setAlphaBlendOp(vk::BlendOp::eAdd)
            .setSrcColorBlendFactor(vk::BlendFactor::eSrcAlpha)
            .setDstColorBlendFactor(vk::BlendFactor::eOne)
            .setColorBlendOp(vk::BlendOp::eAdd);
    } else if (this->blend_mode == BlendMode::ALPHA) {
        this->m_attachment_state.setBlendEnable(true)
            .setSrcAlphaBlendFactor(vk::BlendFactor::eOne)
            .setDstAlphaBlendFactor(vk::BlendFactor::eZero)
            .setAlphaBlendOp(vk::BlendOp::eAdd)
            .setSrcColorBlendFactor(vk::BlendFactor::eSrcAlpha)
            .setDstColorBlendFactor(vk::BlendFactor::eOneMinusSrcAlpha)
            .setColorBlendOp(vk::BlendOp::eAdd);
    }
}

void GraphicsPipelineBuilder::init_colour_blend_state() {
    this->m_colour_blend_state = vk::PipelineColorBlendStateCreateInfo{}
                                     .setLogicOp(vk::LogicOp::eCopy)
                                     .setLogicOpEnable(false)
                                     .setAttachmentCount(1)
                                     .setAttachments(this->m_attachment_state);
}

void GraphicsPipelineBuilder::init_rendering() {
    this->m_rendering_info =
        vk::PipelineRenderingCreateInfo{}
            .setColorAttachmentFormats(this->colour_attachment_format)
            .setColorAttachmentCount(1)
            .setDepthAttachmentFormat(this->depth_attachment_format);
}

void GraphicsPipelineBuilder::init_dynamic_state() {
    this->m_dynamic_state =
        vk::PipelineDynamicStateCreateInfo{}.setDynamicStates(
            this->dynamic_states);
}

void GraphicsPipelineBuilder::init_input_assembly() {
    this->m_input_assembly = vk::PipelineInputAssemblyStateCreateInfo{}
                                 .setTopology(this->primitive_topology)
                                 .setPrimitiveRestartEnable(false);
}

void GraphicsPipelineBuilder::init_rasterisation_state() {
    this->m_rasterisation_state =
        vk::PipelineRasterizationStateCreateInfo{}
            .setPolygonMode(this->polygon_mode)
            .setLineWidth(1.0)
            .setCullMode(vk::CullModeFlagBits::eBack)
            .setFrontFace(vk::FrontFace::eCounterClockwise);
}

void GraphicsPipelineBuilder::init_multisample_state() {
    this->m_multisample_state =
        vk::PipelineMultisampleStateCreateInfo{}
            .setSampleShadingEnable(false)
            .setRasterizationSamples(vk::SampleCountFlagBits::e1)
            .setMinSampleShading(1.0)
            .setPSampleMask(nullptr)
            .setAlphaToCoverageEnable(false)
            .setAlphaToOneEnable(false);
}

void ::GraphicsPipelineBuilder::init_depth_stencil_state() {
    this->m_depth_stencil_state = vk::PipelineDepthStencilStateCreateInfo{}
                                      .setDepthTestEnable(false)
                                      .setDepthWriteEnable(false)
                                      .setDepthCompareOp(vk::CompareOp::eNever)
                                      .setDepthBoundsTestEnable(false)
                                      .setStencilTestEnable(false)
                                      .setFront({})
                                      .setBack({})
                                      .setMinDepthBounds(0.0)
                                      .setMaxDepthBounds(1.0);
}
