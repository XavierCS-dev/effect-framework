#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/rendergraph/render_context.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <print>
#include <span>
#include <vector>

using namespace effect::renderer;

const vulkan::UnmanagedBuffer& RenderContext::get(BufferID buffer) {
    return m_gpu_resources.get(buffer).value();
}
const vulkan::Image& RenderContext::get(ImageID image) {
    return m_gpu_resources.get(image).value();
}

vk::DeviceAddress RenderContext::get_buffer_address(BufferID buffer) {
    return m_gpu_resources.get_buffer_address(buffer);
}

void RenderContext::bind_descriptors(vk::PipelineBindPoint bind_point) {
    std::vector<vk::DescriptorSet> sets{};
    sets.reserve(pipeline.image_capabilities.size());
    for (auto descriptor : pipeline.image_capabilities) {
        sets.emplace_back(
            m_gpu_resources.get_descriptor_set(descriptor).set.set);
    }

    command_buffer.bindDescriptorSets(bind_point, pipeline.layout, 0, sets, {});
}

void RenderContext::bind_pipeline(vk::PipelineBindPoint bind_point) {
    command_buffer.bindPipeline(bind_point, pipeline.pipeline);
}

vk::RenderingAttachmentInfo RenderContext::colour_rendering_attachment_info(
    ImageID attachment, vk::AttachmentLoadOp load_op,
    vk::ClearColorValue clear_colour) {
    auto colour_image = get(attachment);
    return vk::RenderingAttachmentInfo{}
        .setImageView(colour_image.image_view)
        .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
        .setLoadOp(load_op)
        .setStoreOp(vk::AttachmentStoreOp::eStore)
        .setClearValue(vk::ClearValue{}.setColor(clear_colour));
}

vk::RenderingAttachmentInfo
RenderContext::depth_rendering_attachment_info(ImageID attachment,
                                               vk::AttachmentLoadOp load_op) {
    auto depth_image = get(attachment);
    return vk::RenderingAttachmentInfo{}
        .setImageView(depth_image.image_view)
        .setImageLayout(vk::ImageLayout::eDepthAttachmentOptimal)
        .setLoadOp(load_op)
        .setStoreOp(vk::AttachmentStoreOp::eStore)
        .setClearValue(vk::ClearValue{}.setDepthStencil(
            vk::ClearDepthStencilValue{}.setDepth(0.0f)));
}

vk::Viewport RenderContext::viewport(vk::Extent2D extent) {
    return vk::Viewport{}
        .setX(0)
        .setY(extent.height)
        .setMinDepth(0.0)
        .setMaxDepth(1.0)
        .setWidth(extent.width)
        .setHeight(-static_cast<int32_t>(swapchain_extent.height));
}

vk::Extent2D RenderContext::render_extent(ImageID atttachment) {
    auto image = m_gpu_resources.get(atttachment);
    if (!image) {
        effect::log_err(
            "Invalid image ID when requiesting render extent from context",
            std::source_location::current(), true);
    }
    return vk::Extent2D{image->extent.width, image->extent.height};
}
