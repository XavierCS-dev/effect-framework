#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/depth_attachment.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <format>
#include <print>

using namespace effect::renderer::vulkan;
using namespace effect::renderer;

void GPUResources::destroy() {
    for (auto& attachment : m_colour_attachments) {
        free_colour_attachment(attachment);
    }
    for (auto& attachment : m_depth_attachments) {
        free_depth_attachment(attachment);
    }

    for (auto& buffer : m_buffers) {
        free_buffer(buffer);
    }
    for (auto& image : m_images) {
        free_image(image);
    }
    for (auto& sampler : m_samplers) {
        free_sampler(sampler);
    }
    for (auto& set : m_descriptor_sets) {
        free_descriptor_set(set);
    }
    for (auto& pipeline : m_pipelines) {
        free_pipeline(pipeline);
    }

    m_colour_attachments.clear();
    m_depth_attachments.clear();
    m_buffers.clear();
    m_images.clear();
    m_samplers.clear();
    m_descriptor_sets.clear();
    m_pipelines.clear();
}

PipelineHandle GPUResources::create_pipeline(const PipelineDesc& desc) {
    auto pipeline = build_pipeline(desc);
    return {.idx = m_pipelines.insert(std::move(pipeline))};
}

ImageHandle GPUResources::create_image(const ImageDesc& desc) {
    auto image = build_image(desc);
    return {.idx = m_images.insert(std::move(image))};
}

BufferHandle GPUResources::create_buffer(const BufferDesc& desc) {
    auto buffer = build_buffer(desc);
    return {.idx = m_buffers.insert(std::move(buffer))};
}

SamplerHandle GPUResources::create_sampler(const SamplerDesc& desc) {
    auto sampler = build_sampler(desc);
    return {.idx = m_samplers.insert(std::move(sampler))};
}

DescriptorSetHandle
GPUResources::create_descriptor_set(const DescriptorSetDesc& desc) {
    auto set = build_descriptor_set(desc);
    return {.idx = m_descriptor_sets.insert(std::move(set))};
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

ColourAttachmentHandle
GPUResources::create_colour_attachment(const ColourAttachmentDesc& desc) {

    return {.idx = m_colour_attachments.insert(build_colour_attachment(desc))};
}

DepthAttachmentHandle
GPUResources::create_depth_attachment(const DepthAttachmentDesc& desc) {

    return {.idx = m_depth_attachments.insert(build_depth_attachment(desc))};
}

void GPUResources::destroy_pipeline(const PipelineHandle& handle) {
    auto pipeline = m_pipelines.pop(handle.idx).value();
    free_pipeline(pipeline);
}

void GPUResources::destroy_image(const ImageHandle& handle) {

    auto image = m_images.pop(handle.idx).value();
    free_image(image);
}

void GPUResources::destroy_buffer(const BufferHandle& handle) {
    auto buffer = m_buffers.pop(handle.idx).value();
    free_buffer(buffer);
}

void GPUResources::destroy_sampler(const SamplerHandle& handle) {
    auto sampler = m_samplers.pop(handle.idx).value();
    free_sampler(sampler);
}

void GPUResources::destroy_descriptor_set(const DescriptorSetHandle& handle) {
    auto descriptor_set = m_descriptor_sets.pop(handle.idx).value();
    free_descriptor_set(descriptor_set);
}

void GPUResources::destroy_depth_attachment(
    const DepthAttachmentHandle& handle) {
    auto depth_attachment = m_depth_attachments.pop(handle.idx).value();
    free_depth_attachment(depth_attachment);
}

void GPUResources::destroy_colour_attachment(
    const ColourAttachmentHandle& handle) {
    auto colour_attachment = m_colour_attachments.pop(handle.idx).value();
    free_colour_attachment(colour_attachment);
}

void GPUResources::set_swapchain_info(const SwapchainInfo& info) {
    bool extent_changed = info.extent.width != m_swapchain_info.extent.width ||
                          info.extent.height != m_swapchain_info.extent.height;
    bool format_changed = info.format != m_swapchain_info.format;

    m_swapchain_info = info;

    if (extent_changed && format_changed) {
        for (auto& attachment : m_colour_attachments) {
            ColourAttachmentDesc desc = {.scaling_mode =
                                             attachment.scaling_mode,
                                         .extent = attachment.extent,
                                         .scale = attachment.scale};
            free_colour_attachment(attachment);
            attachment = build_colour_attachment(desc);
        }

        for (auto& attachment : m_depth_attachments) {
            if (attachment.scaling_mode ==
                AttachmentScaling::eLockToSwapchain) {

                DepthAttachmentDesc desc = {.scaling_mode =
                                                attachment.scaling_mode,
                                            .extent = attachment.extent,
                                            .scale = attachment.scale};
                free_depth_attachment(attachment);
                attachment = build_depth_attachment(desc);
            }
        }
    } else if (extent_changed) {
        for (auto& attachment : m_colour_attachments) {
            if (attachment.scaling_mode ==
                AttachmentScaling::eLockToSwapchain) {
                ColourAttachmentDesc desc = {.scaling_mode =
                                                 attachment.scaling_mode,
                                             .extent = attachment.extent,
                                             .scale = attachment.scale};
                free_colour_attachment(attachment);
                attachment = build_colour_attachment(desc);
            }
        }
        for (auto& attachment : m_depth_attachments) {
            if (attachment.scaling_mode ==
                AttachmentScaling::eLockToSwapchain) {

                DepthAttachmentDesc desc = {.scaling_mode =
                                                attachment.scaling_mode,
                                            .extent = attachment.extent,
                                            .scale = attachment.scale};
                free_depth_attachment(attachment);
                attachment = build_depth_attachment(desc);
            }
        }

    } else if (format_changed) {
        for (auto& attachment : m_colour_attachments) {
            ColourAttachmentDesc desc = {.scaling_mode =
                                             attachment.scaling_mode,
                                         .extent = attachment.extent,
                                         .scale = attachment.scale};
            free_colour_attachment(attachment);
            attachment = build_colour_attachment(desc);
        }
    }
}

void GPUResources::set_viewport_info(const ViewportInfo& info) {
    bool extent_changed = info.extent.width != m_viewport_info.extent.width ||
                          info.extent.height != m_viewport_info.extent.height;
    m_viewport_info = info;

    if (extent_changed) {
        for (auto& attachment : m_colour_attachments) {
            if (attachment.scaling_mode == AttachmentScaling::eLockToViewport) {
                ColourAttachmentDesc desc = {.scaling_mode =
                                                 attachment.scaling_mode,
                                             .extent = attachment.extent,
                                             .scale = attachment.scale};
                free_colour_attachment(attachment);
                attachment = build_colour_attachment(desc);
            }
        }
        for (auto& attachment : m_depth_attachments) {
            if (attachment.scaling_mode == AttachmentScaling::eLockToViewport) {

                DepthAttachmentDesc desc = {.scaling_mode =
                                                attachment.scaling_mode,
                                            .extent = attachment.extent,
                                            .scale = attachment.scale};
                free_depth_attachment(attachment);
                attachment = build_depth_attachment(desc);
            }
        }
    }
}
