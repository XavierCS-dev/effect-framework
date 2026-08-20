#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/pipeline/graphics_pipeline.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "vulkan/vulkan.hpp"
#include <print>

using namespace effect::renderer;
using namespace effect::renderer::vulkan;

Pipeline GPUResources::build_pipeline(const PipelineDesc& desc) {
    return m_device.create_pipeline(desc);
}

Image GPUResources::build_image(const ImageDesc& desc) {
    return m_device.create_image(desc);
}

UnmanagedBuffer GPUResources::build_buffer(const BufferDesc& desc) {
    return m_device.create_buffer(desc);
}

Sampler GPUResources::build_sampler(const SamplerDesc& desc) {
    return m_device.create_sampler(desc);
}

DescriptorSet
GPUResources::build_descriptor_set(const DescriptorSetDesc& desc) {
    return m_device.create_descriptor_set(desc);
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
         .format = m_swapchain_info.format,
         .extent = extent});
    return {.image = image,
            .scaling_mode = desc.scaling_mode,
            .scale = desc.scale,
            .extent = extent};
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

GraphicsPipeline
GPUResources::build_graphics_pipeline(const GraphicsPipelineDesc& desc) {
    // TODO: Insert texture and sampler descriptor set layout and create custom
    // descriptor set for attachments

    [[maybe_unused]]
    auto _ = desc;

    /*
    auto pipeline = m_device.create_pipeline(
        {.out_attachment_format = m_swapchain_info.format,
         .enable_alpha = desc.enable_alpha,
         .src_colour_factor = vk::BlendFactor::eSrcAlpha,
         .dst_colour_factor = vk::BlendFactor::eOneMinusSrcAlpha,
         .enable_depth_testing = true,
         .shaders = {ShaderStage{.stage = vk::ShaderStageFlagBits::eVertex,
                                 .path = desc.vertex_shader,
                                 .entry_point = "main_vertex"},
                     ShaderStage{.stage = vk::ShaderStageFlagBits::eFragment,
                                 .path = desc.fragment_shader,
                                 .entry_point = "main_fragment"}},
         .layouts = {},
         .push_constant_ranges = desc.push_constant_ranges}); */

    return {};
}
