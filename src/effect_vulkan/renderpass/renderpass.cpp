#include "effect_vulkan/renderpass/renderpass.h"
#include "effect/descriptors/descriptors.h"
#include "effect/descriptors/pipeline_descriptors.h"
#include "effect_vulkan/util/util.h"

using namespace effect::api::vulkan;

void RenderPass::set_scissor(effect::Rect2D scissor) {
    m_cmd.setScissor(0, effect::api::vulkan::as_vulkan(scissor));
}

void RenderPass::set_viewport(effect::Viewport viewport) {
    m_cmd.setViewport(0, effect::api::vulkan::as_vulkan(viewport));
}

void RenderPass::bind_pipeline(Pipeline& pipeline,
                               effect::PipelineBindPoint stage) {
    m_cmd.bindPipeline(effect::api::vulkan::as_vulkan(stage),
                       pipeline.pipeline());
}

void RenderPass::draw(uint32_t vertex_count, uint32_t instance_count,
                      uint32_t first_vertex, uint32_t first_instance) {
    // TODO: going to need pipeline barrier here to stop the image being
    // accessed early
    m_cmd.draw(vertex_count, instance_count, first_vertex, first_instance);
}

void RenderPass::bind_descriptors(std::vector<vk::DescriptorSet>& descriptors,
                                  vk::PipelineLayout layout) {
    m_cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, layout, 0,
                             descriptors, nullptr);
}
