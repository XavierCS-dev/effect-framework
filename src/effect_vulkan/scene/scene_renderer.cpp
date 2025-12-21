#include "effect_vulkan/pipeline/push_constants.h"
#include "effect_vulkan/rendering/render_context.h"
#include "effect_vulkan/scene/scene_data.h"
#include "effect_vulkan/scene/scene_renderer.h"
#include <cstdint>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

using namespace effect::api::vulkan;

void SceneRenderer::draw(const RenderContext& ctx, vk::CommandBuffer cmd) {
    // It is assumed the images have already been transitioned
    auto clear_value = vk::ClearValue{}.setColor({0.0f, 0.0, 0.0, 1.0});
    auto depth_clear = vk::ClearValue{}.setDepthStencil(
        vk::ClearDepthStencilValue{}.setDepth(0.0));
    auto rendering_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(ctx.target_view)
            .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eClear)
            .setStoreOp(vk::AttachmentStoreOp::eStore)
            .setClearValue(clear_value);
    auto depth_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(ctx.depth_view)
            .setImageLayout(vk::ImageLayout::eDepthAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eClear)
            .setStoreOp(vk::AttachmentStoreOp::eStore)
            .setClearValue(depth_clear);
    auto rendering_info = vk::RenderingInfo{}
                              .setRenderArea(ctx.render_area)
                              .setLayerCount(1)
                              .setColorAttachments(rendering_attachment_info)
                              .setPDepthAttachment(&depth_attachment_info);
    cmd.beginRendering(rendering_info);
    cmd.bindPipeline(vk::PipelineBindPoint::eGraphics, ctx.pipeline);
    cmd.setViewport(0, ctx.viewport);
    cmd.setScissor(0, ctx.scissor);
    const auto push_constants =
        VertexPushConstants{ctx.vertex_buffer, ctx.instance_buffer};
    cmd.pushConstants(ctx.pipeline_layout, vk::ShaderStageFlagBits::eVertex, 0,
                      sizeof(VertexPushConstants), &push_constants);
    cmd.bindIndexBuffer(ctx.index_buffer, 0, vk::IndexType::eUint32);
    cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                           ctx.pipeline_layout, 0, ctx.descriptor_sets, {});

    for (auto& draw : ctx.draw_commands) {
        auto push_constants =
            FragmentPushConstants{draw.texture_idx, draw.sampler_idx};
        cmd.pushConstants(ctx.pipeline_layout,
                          vk::ShaderStageFlagBits::eFragment,
                          sizeof(VertexPushConstants),
                          sizeof(FragmentPushConstants), &push_constants);
        cmd.drawIndexed(draw.index_count, draw.instance_count, draw.first_index,
                        draw.vertex_offset, draw.first_instance);
    }

    cmd.endRendering();
}
