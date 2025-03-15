#include "graphics_pipeline_builder.h"
#include "pipeline.h"
#include "pipeline_builder.h"
#include "vertex.h"
#include "vulkan_handles.h"
#include <memory>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;
using namespace graphics;

Pipeline GraphicsPipelineBuilder::build(VulkanHandles& handles) {
    auto info = vk::GraphicsPipelineCreateInfo{}
                    .setPVertexInputState(this->vertex_state
                    .setStages(this->stages)
                    .setPInputAssemblyState(this->input_assembly)
                    .setPTessellationState(this->tessellation_state)
                    .setPViewportState(this->viewport_state)
                    .setPRasterizationState(this->rasterisation_state)
                    .setPMultisampleState(this->multisample_state)
                    .setPDepthStencilState(this->depth_stencil_state)
                    .setPColorBlendState(this->colour_blend_state)
                    .setPDynamicState(this->dynamic_state)
                    .setLayout(this->layout)
                    .setRenderPass(nullptr);
    auto pipeline = handles.device.createGraphicsPipelines(nullptr, info);
    return Pipeline{pipeline, this->layout};
}

void GraphicsPipelineBuilder::init_vertex_state() {
    vertex_bindings_description =
        vk::VertexInputBindingDescription{}
            .setBinding(0)
            .setStride(sizeof(effect::Vertex))
            .setInputRate(vk::VertexInputRate::eVertex);
    auto offset = 0;
    auto position = vk::VertexInputAttributeDescription{}
                        .setBinding(0)
                        .setLocation(0)
                        .setFormat(vk::Format::eR32G32B32Sfloat)
                        .setOffset(offset);
    offset += sizeof(Vertex::position);
    auto uv_x = vk::VertexInputAttributeDescription{}
                    .setBinding(0)
                    .setLocation(1)
                    .setFormat(vk::Format::eR32Sfloat)
                    .setOffset(sizeof(Vertex::position));
    offset += sizeof(Vertex::uv_x);
    auto normal = vk::VertexInputAttributeDescription{}
                      .setBinding(0)
                      .setLocation(2)
                      .setFormat(vk::Format::eR32G32B32Sfloat)
                      .setOffset(offset);
    offset += sizeof(Vertex::normal);
    auto uv_y = vk::VertexInputAttributeDescription{}
                    .setBinding(0)
                    .setLocation(3)
                    .setFormat(vk::Format::eR32Sfloat)
                    .setOffset(offset);
    offset += sizeof(Vertex::uv_y);
    auto colour = vk::VertexInputAttributeDescription{}
                      .setBinding(0)
                      .setLocation(3)
                      .setFormat(vk::Format::eR32G32B32A32Sfloat)
                      .setOffset(offset);
    this->vertex_attribute_descriptions.emplace_back(position);
    this->vertex_attribute_descriptions.emplace_back(uv_x);
    this->vertex_attribute_descriptions.emplace_back(uv_y);
    this->vertex_attribute_descriptions.emplace_back(colour);
    this->vertex_state =
        vk::PipelineVertexInputStateCreateInfo{}
            .setVertexAttributeDescriptions(this->vertex_attribute_descriptions)
            .setVertexBindingDescriptions(vertex_bindings_description);
}

void GraphicsPipelineBuilder::init_input_assembly() {
    this->input_assembly =
        vk::PipelineInputAssemblyStateCreateInfo{}
            .setPrimitiveRestartEnable(false)
            .setTopology(vk::PrimitiveTopology::eTriangleList);
}

void GraphicsPipelineBuilder::init_tessellation_state() {
    this->tessellation_state = vk::PipelineTessellationStateCreateInfo{};
}

void GraphicsPipelineBuilder::init_viewport_state() {
    this->viewport_state = vk::PipelineViewportStateCreateInfo{}
                               .setViewportCount(this->viewport_count)
                               .setScissorCount(this->scissor_count);
}

void GraphicsPipelineBuilder::init_rasterisation_state() {
    this->rasterisation_state =
        vk::PipelineRasterizationStateCreateInfo{}
            .setDepthClampEnable(false)
            .setRasterizerDiscardEnable(false)
            .setPolygonMode(vk::PolygonMode::eFill)
            .setCullMode(vk::CullModeFlagBits::eBack)
            .setFrontFace(vk::FrontFace::eCounterClockwise)
            .setDepthBiasEnable(false)
            .setDepthBiasClamp(0.0)
            .setDepthBiasSlopeFactor(0.0)
            .setLineWidth(1.0);
}

void GraphicsPipelineBuilder::init_dynamic_state() {
    this->dynamic_state = vk::PipelineDynamicStateCreateInfo{}.setDynamicStates(
        this->dynamic_states);
}

void GraphicsPipelineBuilder::init_multisample_state() {
    this->multisample_state =
        vk::PipelineMultisampleStateCreateInfo{}
            .setRasterizationSamples(this->msaa_sample_count)
            .setSampleShadingEnable(
                static_cast<int>(this->msaa_sample_count) > 0 ? true : false)
            .setMinSampleShading(1.0)
            .setAlphaToCoverageEnable(true)
            .setAlphaToOneEnable(false);
}

void GraphicsPipelineBuilder::init_depth_stencil_state() {
    this->depth_stencil_state = vk::PipelineDepthStencilStateCreateInfo{}
                                    .setDepthTestEnable(false)
                                    .setStencilTestEnable(false)
                                    .setDepthBoundsTestEnable(false)
                                    .setDepthWriteEnable(false);
}

void GraphicsPipelineBuilder::init_colour_blend_state() {
    auto attachment =
        vk::PipelineColorBlendAttachmentState{}.setBlendEnable(false);
    this->colour_blend_state = vk::PipelineColorBlendStateCreateInfo{}
                                   .setLogicOpEnable(false)
                                   .setAttachmentCount(1)
                                   .setAttachments(attachment);
}
