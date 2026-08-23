#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/pipeline/graphics_pipeline.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "vulkan/vulkan.hpp"
#include <print>
#include <set>
#include <string>
#include <vector>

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

template <typename T>
void get_descriptor_bindings(
    std::set<uint32_t>& binding_nums,
    std::vector<vk::DescriptorSetLayoutBinding>& bindings,
    std::span<const T> attachments) {

    for (auto& attachment : attachments) {
        auto success = binding_nums.insert(attachment.binding);
        if (!success.second) {
            effect::log_err(std::format("Failed to create pipeline, multiple "
                                        "depth attachments sharing binding {}",
                                        attachment.binding),
                            std::source_location::current(), true);
        }
        vk::ShaderStageFlags stages{};
        switch (attachment.stage) {
        case effect::renderer::GraphicsShaderStage::eFragment:
            stages |= vk::ShaderStageFlagBits::eFragment;
            break;
        case effect::renderer::GraphicsShaderStage::eVertex:
            stages |= vk::ShaderStageFlagBits::eVertex;
            break;
        }
        bindings.push_back(
            vk::DescriptorSetLayoutBinding{}
                .setBinding(attachment.binding)
                .setDescriptorCount(1)
                .setDescriptorType(vk::DescriptorType::eInputAttachment)
                .setStageFlags(stages));
    }
}

GraphicsPipeline
GPUResources::build_graphics_pipeline(const GraphicsPipelineDesc& desc) {
    // TODO: Insert texture and sampler descriptor set layout and create custom
    // descriptor set for attachments

    [[maybe_unused]]
    auto _ = desc;

    std::set<uint32_t> binding_nums{};

    std::vector<vk::DescriptorSetLayoutBinding> bindings{};

    get_descriptor_bindings<DepthAttachmentBinding>(binding_nums, bindings,
                                                    desc.depth_attachments);

    get_descriptor_bindings<ColourAttachmentBinding>(binding_nums, bindings,
                                                     desc.colour_attachments);

    auto set_layout = m_device.create_descriptor_set_layout(
        {.layout_info =
             vk::DescriptorSetLayoutCreateInfo{}.setBindings(bindings).setFlags(
                 vk::DescriptorSetLayoutCreateFlagBits::eUpdateAfterBindPool)});
    auto set = m_device.create_descriptor_set(set_layout);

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
         .layouts = {m_tex_sampler_set_layout.layout, set_layout.layout},
         .push_constant_ranges = desc.push_constant_ranges});

    return {.pipeline = pipeline,
            .descriptor_set = set,
            .descriptor_set_layout = set_layout};
}
