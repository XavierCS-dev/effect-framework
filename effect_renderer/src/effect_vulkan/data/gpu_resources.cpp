#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/depth_attachment.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/graphics_pipeline.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <format>
#include <print>

using namespace effect::renderer::vulkan;
using namespace effect::renderer;

void GPUResources::destroy() {
    for (auto [idx, attachment] : m_colour_attachments) {
        free_colour_attachment(attachment);
    }
    for (auto [idx, attachment] : m_depth_attachments) {
        free_depth_attachment(attachment);
    }

    for (auto [idx, buffer] : m_buffers) {
        free_buffer(buffer);
    }
    for (auto [idx, image] : m_images) {
        free_image(image);
    }
    for (auto [idx, sampler] : m_samplers) {
        free_sampler(sampler);
    }
    for (auto [idx, pipeline] : m_pipelines) {
        free_pipeline(pipeline);
    }

    for (auto [idx, pipeline] : m_graphics_pipelines) {
        free_graphics_pipeline(pipeline);
    }

    m_colour_attachments.clear();
    m_depth_attachments.clear();
    m_buffers.clear();
    m_images.clear();
    m_samplers.clear();
    m_pipelines.clear();
    m_device.destroy_descriptor_set(m_tex_sampler_set);
    m_device.destroy_descriptor_set_layout(m_tex_sampler_set_layout);
    m_device.destroy_descriptor_set(m_attachment_set);
    m_device.destroy_descriptor_set_layout(m_attachment_set_layout);
}

std::array<vk::DescriptorSet, 2> GPUResources::get_graphics_descriptor_sets() {
    return std::array{m_tex_sampler_set.set, m_attachment_set.set};
}

PipelineID GPUResources::create_pipeline(const PipelineDesc& desc) {
    auto pipeline = build_pipeline(desc);
    return {.idx = m_pipelines.insert(std::move(pipeline))};
}

ImageID GPUResources::create_image(const ImageDesc& desc) {
    auto image = build_image(desc);
    return {.idx = m_images.insert(std::move(image))};
}

BufferID GPUResources::create_buffer(const BufferDesc& desc) {
    auto buffer = build_buffer(desc);
    return {.idx = m_buffers.insert(std::move(buffer))};
}

SamplerID GPUResources::create_sampler(const SamplerDesc& desc) {
    auto sampler = build_sampler(desc);
    return {.idx = m_samplers.insert(std::move(sampler))};
}

vk::Extent3D GPUResources::get_extent(vk::Extent3D extent,
                                      AttachmentScaling scaling_mode,
                                      float scale) {
    switch (scaling_mode) {
    case AttachmentScaling::eNone:
        return vk::Extent3D{static_cast<uint32_t>(extent.width * scale),
                            static_cast<uint32_t>(extent.height * scale), 1};
        break;
    case AttachmentScaling::eLockToSwapchain:
        return vk::Extent3D{
            static_cast<uint32_t>(m_swapchain_info.extent.width * scale),
            static_cast<uint32_t>(m_swapchain_info.extent.height * scale), 1};
        break;
    case AttachmentScaling::eLockToViewport:
        return vk::Extent3D{
            static_cast<uint32_t>(m_viewport_info.extent.width * scale),
            static_cast<uint32_t>(m_viewport_info.extent.height * scale), 1};
        break;
    [[unlikely]]
    default:
        effect::log_err(std::format("Invalid scaling mode: {}!",
                                    static_cast<uint32_t>(scaling_mode)),
                        std::source_location::current(), true);
    };
    // for compilers that are unable to tell all paths are covered
    return {};
}

void GPUResources::update_attachment_set(const ColourAttachmentID& id) {
    auto attachment = m_colour_attachments.get(id.idx);
    m_device.update_descriptor_sets(
        m_attachment_set,
        DescriptorWriteDesc{.type = vk::DescriptorType::eInputAttachment,
                            .binding = COLOUR_ATTACHMENT_BINDING,
                            .array_element = id.idx.index,
                            .image_layout =
                                vk::ImageLayout::eRenderingLocalRead,
                            .image_view = attachment->image.image_view,
                            .sampler = nullptr});
}

void GPUResources::update_attachment_set(const DepthAttachmentID& id) {
    auto attachment = m_depth_attachments.get(id.idx);
    m_device.update_descriptor_sets(
        m_attachment_set,
        DescriptorWriteDesc{.type = vk::DescriptorType::eInputAttachment,
                            .binding = DEPTH_ATTACHMENT_BINDING,
                            .array_element = id.idx.index,
                            .image_layout =
                                vk::ImageLayout::eRenderingLocalRead,
                            .image_view = attachment->image.image_view,
                            .sampler = nullptr});
}

ColourAttachmentID
GPUResources::create_colour_attachment(const ColourAttachmentDesc& desc) {

    ColourAttachmentID attachment_id = {
        .idx = m_colour_attachments.insert(build_colour_attachment(desc))};
    update_attachment_set(attachment_id);
    return attachment_id;
}

DepthAttachmentID
GPUResources::create_depth_attachment(const DepthAttachmentDesc& desc) {
    DepthAttachmentID attachment_id = {
        .idx = m_depth_attachments.insert(build_depth_attachment(desc))};
    update_attachment_set(attachment_id);
    return attachment_id;
}

GraphicsPipelineID
GPUResources::create_graphics_pipeline(const GraphicsPipelineDesc& desc) {
    return {.idx = m_graphics_pipelines.insert(build_graphics_pipeline(desc))};
}

void GPUResources::destroy_pipeline(const PipelineID& id) {
    auto pipeline = m_pipelines.pop(id.idx).value();
    free_pipeline(pipeline);
}

void GPUResources::destroy_image(const ImageID& id) {

    auto image = m_images.pop(id.idx).value();
    free_image(image);
}

void GPUResources::destroy_buffer(const BufferID& id) {
    auto buffer = m_buffers.pop(id.idx).value();
    free_buffer(buffer);
}

void GPUResources::destroy_sampler(const SamplerID& id) {
    auto sampler = m_samplers.pop(id.idx).value();
    free_sampler(sampler);
}

void GPUResources::destroy_depth_attachment(const DepthAttachmentID& id) {
    auto depth_attachment = m_depth_attachments.pop(id.idx).value();
    free_depth_attachment(depth_attachment);
}

void GPUResources::destroy_colour_attachment(const ColourAttachmentID& id) {
    auto colour_attachment = m_colour_attachments.pop(id.idx).value();
    free_colour_attachment(colour_attachment);
}

void GPUResources::destroy_graphics_pipeline(const GraphicsPipelineID& id) {
    auto graphics_pipeline = m_graphics_pipelines.pop(id.idx).value();
    free_graphics_pipeline(graphics_pipeline);
}

void GPUResources::set_swapchain_info(const SwapchainInfo& info) {
    bool extent_changed = info.extent.width != m_swapchain_info.extent.width ||
                          info.extent.height != m_swapchain_info.extent.height;
    bool format_changed = info.format != m_swapchain_info.format;

    m_swapchain_info = info;

    if (extent_changed && format_changed) {
        for (auto [idx, attachment] : m_colour_attachments) {
            ColourAttachmentDesc desc = {.scaling_mode =
                                             attachment.scaling_mode,
                                         .extent = attachment.extent,
                                         .scale = attachment.scale};
            free_colour_attachment(attachment);
            attachment = build_colour_attachment(desc);
            update_attachment_set(ColourAttachmentID{.idx = idx});
        }

        for (auto [idx, attachment] : m_depth_attachments) {
            if (attachment.scaling_mode ==
                AttachmentScaling::eLockToSwapchain) {

                DepthAttachmentDesc desc = {.scaling_mode =
                                                attachment.scaling_mode,
                                            .extent = attachment.extent,
                                            .scale = attachment.scale};
                free_depth_attachment(attachment);
                attachment = build_depth_attachment(desc);
                update_attachment_set(DepthAttachmentID{.idx = idx});
            }
        }
    } else if (extent_changed) {
        for (auto [idx, attachment] : m_colour_attachments) {
            if (attachment.scaling_mode ==
                AttachmentScaling::eLockToSwapchain) {
                ColourAttachmentDesc desc = {.scaling_mode =
                                                 attachment.scaling_mode,
                                             .extent = attachment.extent,
                                             .scale = attachment.scale};
                free_colour_attachment(attachment);
                attachment = build_colour_attachment(desc);
                update_attachment_set(ColourAttachmentID{.idx = idx});
            }
        }
        for (auto [idx, attachment] : m_depth_attachments) {
            if (attachment.scaling_mode ==
                AttachmentScaling::eLockToSwapchain) {

                DepthAttachmentDesc desc = {.scaling_mode =
                                                attachment.scaling_mode,
                                            .extent = attachment.extent,
                                            .scale = attachment.scale};
                free_depth_attachment(attachment);
                attachment = build_depth_attachment(desc);
                update_attachment_set(DepthAttachmentID{.idx = idx});
            }
        }

    } else if (format_changed) {
        for (auto [idx, attachment] : m_colour_attachments) {
            ColourAttachmentDesc desc = {.scaling_mode =
                                             attachment.scaling_mode,
                                         .extent = attachment.extent,
                                         .scale = attachment.scale};
            free_colour_attachment(attachment);
            attachment = build_colour_attachment(desc);
            update_attachment_set(ColourAttachmentID{.idx = idx});
        }
    }
}

void GPUResources::set_viewport_info(const ViewportInfo& info) {
    bool extent_changed = info.extent.width != m_viewport_info.extent.width ||
                          info.extent.height != m_viewport_info.extent.height;
    m_viewport_info = info;

    if (extent_changed) {
        for (auto [idx, attachment] : m_colour_attachments) {
            if (attachment.scaling_mode == AttachmentScaling::eLockToViewport) {
                ColourAttachmentDesc desc = {.scaling_mode =
                                                 attachment.scaling_mode,
                                             .extent = attachment.extent,
                                             .scale = attachment.scale};
                free_colour_attachment(attachment);
                attachment = build_colour_attachment(desc);
                update_attachment_set(ColourAttachmentID{.idx = idx});
            }
        }
        for (auto [idx, attachment] : m_depth_attachments) {
            if (attachment.scaling_mode == AttachmentScaling::eLockToViewport) {

                DepthAttachmentDesc desc = {.scaling_mode =
                                                attachment.scaling_mode,
                                            .extent = attachment.extent,
                                            .scale = attachment.scale};
                free_depth_attachment(attachment);
                attachment = build_depth_attachment(desc);
                update_attachment_set(DepthAttachmentID{.idx = idx});
            }
        }
    }
}
