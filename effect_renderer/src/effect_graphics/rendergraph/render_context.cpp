#include "effect_renderer/common.hpp"
#include "effect_renderer/rendergraph/render_context.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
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

void GraphicsContext::set_viewport() {
    command_buffer.setViewport(0, viewport);
}

void GraphicsContext::set_scissor(vk::Offset2D offset, vk::Extent2D size) {
    command_buffer.setScissor(0, vk::Rect2D{offset, size});
}

void GraphicsContext::set_colour_attachments(
    std::span<ColourAttachmentInfo> attachments) {
    m_colour_attachments.assign(attachments.begin(), attachments.end());
}

void GraphicsContext::set_depth_attachments(
    std::span<DepthAttachmentInfo> attachments) {
    m_depth_attachments.assign(attachments.begin(), attachments.end());
}

void GraphicsContext::set_colour_attachments(
    std::vector<ColourAttachmentInfo> attachments) {
    m_colour_attachments = std::move(attachments);
}

void GraphicsContext::set_depth_attachments(
    std::vector<DepthAttachmentInfo> attachments) {
    m_depth_attachments = std::move(attachments);
}

void GraphicsContext::begin_rendering() {
    std::vector<vk::RenderingAttachmentInfo> colour_attachments{};
    colour_attachments.reserve(m_colour_attachments.size());
    std::vector<vk::RenderingAttachmentInfo> depth_attachments{};
    depth_attachments.reserve(m_depth_attachments.size());

    for (auto& attachment : m_colour_attachments) {
        auto& colour_attachment =
            m_gpu_resources.get(attachment.attachment).value();
        colour_attachments.push_back(
            vk::RenderingAttachmentInfo{}
                .setImageView(colour_attachment.image.image_view)
                .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
                .setLoadOp(attachment.load_op)
                .setStoreOp(vk::AttachmentStoreOp::eStore)
                .setClearValue(
                    vk::ClearValue{}.setColor(attachment.clear_value)));
    }

    for (auto& attachment : m_depth_attachments) {
        auto& depth_attachment =
            m_gpu_resources.get(attachment.attachment).value();
        depth_attachments.push_back(
            vk::RenderingAttachmentInfo{}
                .setImageView(depth_attachment.image.image_view)
                .setImageLayout(vk::ImageLayout::eDepthAttachmentOptimal)
                .setLoadOp(attachment.load_op)
                .setStoreOp(vk::AttachmentStoreOp::eStore)
                .setClearValue(vk::ClearValue{}.setDepthStencil(
                    vk::ClearDepthStencilValue{}.setDepth(0.0f).setStencil(
                        0))));
    }
    command_buffer.beginRendering(
        vk::RenderingInfo{}
            .setColorAttachments(colour_attachments)
            .setLayerCount(1)
            .setPDepthAttachment(depth_attachments.data())
            .setRenderArea(vk::Rect2D{vk::Offset2D{0, 0}, swapchain_extent}));
}

void GraphicsContext::end_rendering() { command_buffer.endRendering(); }
