#include "effect/descriptors/descriptors.h"
#include "effect/descriptors/pipeline_descriptors.h"
#include "effect_vulkan/image/render_attachment.h"
#include "effect_vulkan/renderpass/renderpass.h"
#include "effect_vulkan/util/util.h"
#include <print>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

template <typename T> void RenderPass<T>::set_scissor(effect::Rect2D scissor) {
    m_cmd.setScissor(0, effect::api::vulkan::as_vulkan(scissor));
}

template <typename T>
void RenderPass<T>::set_viewport(effect::Viewport viewport) {
    m_cmd.setViewport(0, effect::api::vulkan::as_vulkan(viewport));
}

template <typename T>
void RenderPass<T>::bind_pipeline(Pipeline& pipeline,
                                  effect::PipelineBindPoint stage) {
    m_cmd.bindPipeline(effect::api::vulkan::as_vulkan(stage),
                       pipeline.pipeline());
}

template <typename T>
void RenderPass<T>::draw(uint32_t vertex_count, uint32_t instance_count,
                         uint32_t first_vertex, uint32_t first_instance) {
    // TODO: going to need pipeline barrier here to stop the image being
    // accessed early
    m_cmd.draw(vertex_count, instance_count, first_vertex, first_instance);
}

template <typename T>
void RenderPass<T>::bind_descriptors(
    std::vector<vk::DescriptorSet>& descriptors, vk::PipelineLayout layout) {
    m_cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, layout, 0,
                             descriptors, nullptr);
}

template <typename T> void RenderPass<T>::begin() {

    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
    m_cmd.begin(begin_info);

    auto subresource_range = vk::ImageSubresourceRange{}
                                 .setAspectMask(vk::ImageAspectFlagBits::eColor)
                                 .setBaseArrayLayer(0)
                                 .setBaseMipLevel(0)
                                 .setLayerCount(1)
                                 .setLevelCount(1);

    vk::ImageMemoryBarrier2 image_memory_barrier =
        m_render_attachment.transition_to_drawable();

    auto dependency_info =
        vk::DependencyInfo{}.setImageMemoryBarriers(image_memory_barrier);
    m_cmd.pipelineBarrier2(dependency_info);

    auto rendering_info =
        vk::RenderingInfo{}
            .setRenderArea(effect::api::vulkan::as_vulkan(m_render_area))
            .setLayerCount(1)
            .setViewMask(0)
            .setColorAttachments(m_render_attachment.info());

    m_cmd.beginRendering(rendering_info);
}
