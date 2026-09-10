#include "effect_renderer/common.hpp"
#include "effect_renderer/rendergraph/render_context.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <print>
#include <span>
#include <vector>

using namespace effect::renderer;

const vulkan::UnmanagedBuffer& GraphicsContext::get(BufferID buffer) {
    return m_gpu_resources.get(buffer).value();
}
const vulkan::ColourAttachment&
GraphicsContext::get(ColourAttachmentID colour_attachment) {
    return m_gpu_resources.get(colour_attachment).value();
}
const vulkan::DepthAttachment&
GraphicsContext::get(DepthAttachmentID depth_attachment) {
    return m_gpu_resources.get(depth_attachment).value();
}

vk::DeviceAddress GraphicsContext::get_buffer_address(BufferID buffer) {
    return m_gpu_resources.get_buffer_address(buffer);
}

void GraphicsContext::bind_global_descriptors() {
    command_buffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                                      pipeline.layout, 0,
                                      m_graphics_descriptors, {});
}

void GraphicsContext::bind_pipeline() {
    command_buffer.bindPipeline(vk::PipelineBindPoint::eGraphics,
                                pipeline.pipeline);
}

vk::RenderingAttachmentInfo GraphicsContext::colour_rendering_attachment_info(
    ColourAttachmentID attachment, vk::AttachmentLoadOp load_op,
    vk::ClearColorValue clear_colour) {
    auto colour_image = get(attachment);
    return vk::RenderingAttachmentInfo{}
        .setImageView(colour_image.image.image_view)
        .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
        .setLoadOp(load_op)
        .setStoreOp(vk::AttachmentStoreOp::eStore)
        .setClearValue(vk::ClearValue{}.setColor(clear_colour));
}

vk::RenderingAttachmentInfo
GraphicsContext::depth_rendering_attachment_info(DepthAttachmentID attachment,
                                                 vk::AttachmentLoadOp load_op) {
    auto depth_image = get(attachment);
    return vk::RenderingAttachmentInfo{}
        .setImageView(depth_image.image.image_view)
        .setImageLayout(vk::ImageLayout::eDepthAttachmentOptimal)
        .setLoadOp(load_op)
        .setStoreOp(vk::AttachmentStoreOp::eStore)
        .setClearValue(vk::ClearValue{}.setDepthStencil(
            vk::ClearDepthStencilValue{}.setDepth(0.0f)));
}
