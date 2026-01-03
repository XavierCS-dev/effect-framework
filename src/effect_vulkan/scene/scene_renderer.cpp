#include "effect_vulkan/pipeline/push_constants.h"
#include "effect_vulkan/rendering/draw_cmd.h"
#include "effect_vulkan/rendering/render_context.h"
#include "effect_vulkan/scene/scene_data.h"
#include "effect_vulkan/scene/scene_renderer.h"
#include <array>
#include <cstdint>
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

using namespace effect::api::vulkan;

void SceneRenderer::begin() {

    auto clear_value = vk::ClearValue{}.setColor({0.0f, 0.0, 0.0, 1.0});
    auto depth_clear = vk::ClearValue{}.setDepthStencil(
        vk::ClearDepthStencilValue{}.setDepth(0.0));
    auto rendering_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(m_ctx.target_view)
            .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eClear)
            .setStoreOp(vk::AttachmentStoreOp::eStore)
            .setClearValue(clear_value);
    auto depth_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(m_ctx.depth_view)
            .setImageLayout(vk::ImageLayout::eDepthAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eClear)
            .setStoreOp(vk::AttachmentStoreOp::eStore)
            .setClearValue(depth_clear);
    auto rendering_info = vk::RenderingInfo{}
                              .setRenderArea(m_ctx.render_area)
                              .setLayerCount(1)
                              .setColorAttachments(rendering_attachment_info)
                              .setPDepthAttachment(&depth_attachment_info);
    m_cmd.beginRendering(rendering_info);
    m_cmd.bindPipeline(vk::PipelineBindPoint::eGraphics, m_ctx.pipeline);
    m_cmd.setViewport(0, m_ctx.viewport);
    m_cmd.setScissor(0, m_ctx.scissor);
    m_cmd.pushConstants(m_ctx.pipeline_layout, vk::ShaderStageFlagBits::eVertex,
                        0, sizeof(VertexPushConstants),
                        &m_ctx.buffer_addresses);
    m_cmd.bindIndexBuffer(m_ctx.index_buffer, 0, vk::IndexType::eUint32);
    m_cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                             m_ctx.pipeline_layout, 0, m_ctx.descriptor_sets,
                             {});
}

void SceneRenderer::draw(std::span<DrawCmd> draws) {
    // It is assumed the images have already been transitioned

    for (auto& draw : draws) {
        m_cmd.pushConstants(m_ctx.pipeline_layout,
                            vk::ShaderStageFlagBits::eFragment,
                            sizeof(VertexPushConstants),
                            sizeof(FragmentPushConstants), &draw.texturing_ids);
        m_cmd.drawIndexed(draw.index_count, draw.instance_count,
                          draw.first_index, draw.vertex_offset,
                          draw.first_instance);
    }
}

void SceneRenderer::end() { m_cmd.endRendering(); }
