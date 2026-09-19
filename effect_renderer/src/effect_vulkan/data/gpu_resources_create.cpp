#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/pipeline/graphics_pipeline.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <array>
#include <print>
#include <set>
#include <string>
#include <vector>

using namespace effect::renderer;
using namespace effect::renderer::vulkan;

Image GPUResources::build_image(const ImageDesc& desc) {
    return m_device.create_image(desc);
}

UnmanagedBuffer GPUResources::build_buffer(const BufferDesc& desc) {
    return m_device.create_buffer(desc);
}

Sampler GPUResources::build_sampler(const SamplerDesc& desc) {
    return m_device.create_sampler(desc);
}

ColourAttachment
GPUResources::build_colour_attachment(const ColourAttachmentDesc& desc) {
    auto extent = get_extent(desc.extent, desc.scaling_mode, desc.scale);

    auto image = m_device.create_image(
        {.memory_usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
         .mip_levels = 1,
         .aspect_mask = vk::ImageAspectFlagBits::eColor,
         .usages = vk::ImageUsageFlagBits::eColorAttachment |
                   vk::ImageUsageFlagBits::eInputAttachment,
         .format = desc.format,
         .extent = extent});
    return {.image = image,
            .scaling_mode = desc.scaling_mode,
            .scale = desc.scale,
            .extent = extent,
            .format = desc.format};
}

DepthAttachment
GPUResources::build_depth_attachment(const DepthAttachmentDesc& desc) {
    auto extent = get_extent(desc.extent, desc.scaling_mode, desc.scale);

    auto image = m_device.create_image(
        {.memory_usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
         .mip_levels = 1,
         .aspect_mask = vk::ImageAspectFlagBits::eDepth,
         .usages = vk::ImageUsageFlagBits::eDepthStencilAttachment |
                   vk::ImageUsageFlagBits::eInputAttachment,
         .format = vk::Format::eD32Sfloat,
         .extent = extent});
    return {.image = image,
            .scaling_mode = desc.scaling_mode,
            .scale = desc.scale,
            .extent = extent};
}

Pipeline
GPUResources::build_graphics_pipeline(const GraphicsPipelineDesc& desc) {

    auto pipeline = m_device.create_graphics_pipeline(
        desc, get_graphics_descriptor_set_layouts());
    return pipeline;
}

Pipeline GPUResources::build_compute_pipeline(const ComputePipelineDesc& desc) {
    auto pipeline = m_device.create_compute_pipeline(desc);
    return pipeline;
}
