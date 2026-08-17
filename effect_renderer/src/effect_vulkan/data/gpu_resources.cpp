#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <format>

using namespace effect::renderer::vulkan;
using namespace effect::renderer;

void GPUResources::destroy() {
    for (auto& buffer : m_buffers) {
        m_device.destroy_buffer(buffer);
    }
    for (auto& image : m_images) {
        m_device.destroy_image(image);
    }
    for (auto& sampler : m_samplers) {
        m_device.destroy_sampler(sampler);
    }
    for (auto& set : m_descriptor_sets) {
        m_device.destroy_descriptor_set(set);
    }
    for (auto& pipeline : m_pipelines) {
        m_device.destroy_pipeline(pipeline);
    }
}

PipelineHandle GPUResources::create_pipeline(const PipelineDesc& desc) {
    auto pipeline = m_device.create_pipeline(desc);
    return {.idx = m_pipelines.insert(std::move(pipeline))};
}

ImageHandle GPUResources::create_image(const ImageDesc& desc) {
    auto image = m_device.create_image(desc);
    return {.idx = m_images.insert(std::move(image))};
}

BufferHandle GPUResources::create_buffer(const BufferDesc& desc) {
    auto buffer = m_device.create_buffer(desc);
    return {.idx = m_buffers.insert(std::move(buffer))};
}

SamplerHandle GPUResources::create_sampler(const SamplerDesc& desc) {
    auto sampler = m_device.create_sampler(desc);
    return {.idx = m_samplers.insert(std::move(sampler))};
}

DescriptorSetHandle
GPUResources::create_descriptor_set(const DescriptorSetDesc& desc) {
    auto set = m_device.create_descriptor_set(desc);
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

Image GPUResources::create_colour_attachment_image(vk::Extent3D extent) {
    return m_device.create_image(
        {.memory_usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
         .mip_levels = 0,
         .aspect_mask = vk::ImageAspectFlagBits::eColor,
         .usages = vk::ImageUsageFlagBits::eColorAttachment |
                   vk::ImageUsageFlagBits::eInputAttachment,
         .format = m_swapchain_info.format,
         .extent = extent});
}
Image GPUResources::create_depth_attachment_image(vk::Extent3D extent) {
    return m_device.create_image(
        {.memory_usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
         .mip_levels = 0,
         .aspect_mask = vk::ImageAspectFlagBits::eDepth,
         .usages = vk::ImageUsageFlagBits::eDepthStencilAttachment |
                   vk::ImageUsageFlagBits::eInputAttachment,
         .format = vk::Format::eD32Sfloat,
         .extent = extent});
}

ColourAttachmentHandle
GPUResources::create_colour_attachment(const ColourAttachmentDesc& desc) {

    auto extent = get_extent(desc.extent, desc.scaling_mode, desc.scale);

    auto image = create_colour_attachment_image(extent);
    return {.idx =
                m_colour_attachments.insert({.image = image,
                                             .scaling_mode = desc.scaling_mode,
                                             .scale = desc.scale})};
}

DepthAttachmentHandle
GPUResources::create_depth_attachment(const DepthAttachmentDesc& desc) {

    auto extent = get_extent(desc.extent, desc.scaling_mode, desc.scale);

    auto image = create_depth_attachment_image(extent);
    return {.idx =
                m_depth_attachments.insert({.image = image,
                                            .scaling_mode = desc.scaling_mode,
                                            .scale = desc.scale})};
}

void GPUResources::destroy_pipeline(const PipelineHandle& handle) {
    auto pipeline = m_pipelines.pop(handle.idx).value();
    m_device.destroy_pipeline(pipeline);
}

void GPUResources::destroy_image(const ImageHandle& handle) {

    auto image = m_images.pop(handle.idx).value();
    m_device.destroy_image(image);
}

void GPUResources::destroy_buffer(const BufferHandle& handle) {
    auto buffer = m_buffers.pop(handle.idx).value();
    m_device.destroy_buffer(buffer);
}

void GPUResources::destroy_sampler(const SamplerHandle& handle) {
    auto sampler = m_samplers.pop(handle.idx).value();
    m_device.destroy_sampler(sampler);
}

void GPUResources::destroy_descriptor_set(const DescriptorSetHandle& handle) {
    auto descriptor_set = m_descriptor_sets.pop(handle.idx).value();
    m_device.destroy_descriptor_set(descriptor_set);
}

void GPUResources::destroy_depth_attachment(
    const DepthAttachmentHandle& handle) {
    auto depth_attachment = m_depth_attachments.pop(handle.idx).value();
    m_device.destroy_image(depth_attachment.image);
}

void GPUResources::destroy_colour_attachment(
    const ColourAttachmentHandle& handle) {
    auto colour_attachment = m_colour_attachments.pop(handle.idx).value();
    m_device.destroy_image(colour_attachment.image);
}

void GPUResources::set_swapchain_info(const SwapchainInfo& info) {
    bool extent_changed = info.extent.width != m_swapchain_info.extent.width ||
                          info.extent.height != m_swapchain_info.extent.height;
    bool format_changed = info.format != m_swapchain_info.format;

    m_swapchain_info = info;

    if (format_changed && extent_changed) {
        for (auto& attachment : m_colour_attachments) {
            // If scales by swapchain, update the extent and format,
            // otherwise just update the format
            // INFO: remember to use the get extent function if scales by
            // swapchain, otherwise reuse old extent
        }

        for (auto& attachment : m_depth_attachments) {
            // if scales by swapchain update the extent
        }
    }

    // If the format changed, need to change all colour attachments use it.
    // if the extent changed, need to change colour and depth attachments
    // that are scaled based on swapchain size
}

void GPUResources::set_viewport_info(const ViewportInfo& info) {
    m_viewport_info = info;
}
