#include "effect_common/debug/logger.hpp"
#include "effect_common/util/util.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/util/util.hpp"
#include <print>
#include <vulkan/vk_enum_string_helper.h>

using namespace effect::renderer::vulkan;
using namespace effect::renderer;

Pipeline GPUResources::m_create_pipeline(const Device& device,
                                         const PipelineDesc& desc) {
    if (desc.type != PipelineType::eGraphics) {
        effect::log_err("Pipeline type unsupported",
                        std::source_location::current(), true);
    }

    auto layout_info =
        vk::PipelineLayoutCreateInfo{}.setSetLayouts(desc.layouts);
    std::vector<vk::PushConstantRange> push_ranges{};
    push_ranges.append_range(desc.push_constant_ranges);
    layout_info = layout_info.setPushConstantRanges(push_ranges);

    auto pipeline_layout = device.device().createPipelineLayout(layout_info);

    std::vector<vk::PipelineShaderStageCreateInfo> shader_stage_infos{};
    std::vector<vk::ShaderModule> modules{};
    for (auto& shader_stage : desc.shaders) {
        auto shader_data = effect::util::as_bytes(shader_stage.path);
        auto module_info = vk::ShaderModuleCreateInfo{}.setCode(shader_data);
        auto module = device.device().createShaderModule(module_info);
        modules.emplace_back(module);
        auto shader_info = vk::PipelineShaderStageCreateInfo{}
                               .setModule(module)
                               .setStage(shader_stage.stage)
                               .setPName(shader_stage.entry_point.c_str());
        shader_stage_infos.emplace_back(shader_info);
    }

    auto vertex_input_state_info = vk::PipelineVertexInputStateCreateInfo{};
    auto input_assembly_state_info =
        vk::PipelineInputAssemblyStateCreateInfo{}.setTopology(
            vk::PrimitiveTopology::eTriangleList);
    auto viewport_state_info = vk::PipelineViewportStateCreateInfo{}
                                   .setViewportCount(1)
                                   .setScissorCount(1);
    auto rasterisation_state_info =
        vk::PipelineRasterizationStateCreateInfo{}
            .setFrontFace(vk::FrontFace::eCounterClockwise)
            .setCullMode(vk::CullModeFlagBits::eBack)
            .setPolygonMode(vk::PolygonMode::eFill)
            .setDepthBiasEnable(false)
            .setDepthClampEnable(false)
            .setLineWidth(1.0);

    vk::PipelineDepthStencilStateCreateInfo depth_stencil_state;
    depth_stencil_state = vk::PipelineDepthStencilStateCreateInfo{}
                              .setDepthTestEnable(desc.enable_depth_testing)
                              .setDepthWriteEnable(desc.enable_depth_testing)
                              .setDepthCompareOp(vk::CompareOp::eGreaterOrEqual)
                              .setDepthBoundsTestEnable(false)
                              .setStencilTestEnable(false)
                              .setMinDepthBounds(0.0)
                              .setMaxDepthBounds(1.0);

    auto multisample_state_info =
        vk::PipelineMultisampleStateCreateInfo{}
            .setSampleShadingEnable(false)
            .setRasterizationSamples(vk::SampleCountFlagBits::e1);

    // Enable alpha blending
    auto colour_blend_attachment_state =
        vk::PipelineColorBlendAttachmentState{}
            .setBlendEnable(true)
            .setSrcColorBlendFactor(desc.src_colour_factor)
            .setDstColorBlendFactor(desc.dst_colour_factor)
            .setColorBlendOp(vk::BlendOp::eAdd)
            .setSrcAlphaBlendFactor(vk::BlendFactor::eOne)
            .setDstAlphaBlendFactor(vk::BlendFactor::eZero)
            .setAlphaBlendOp(vk::BlendOp::eAdd)
            .setColorWriteMask(vk::ColorComponentFlagBits::eR |
                               vk::ColorComponentFlagBits::eG |
                               vk::ColorComponentFlagBits::eB |
                               vk::ColorComponentFlagBits::eA);
    auto colour_blend_state_info =
        vk::PipelineColorBlendStateCreateInfo{}
            .setLogicOpEnable(!desc.enable_alpha)
            .setLogicOp(vk::LogicOp::eCopy)
            .setAttachments(colour_blend_attachment_state);
    std::vector<vk::DynamicState> dynamic_states{vk::DynamicState::eViewport,
                                                 vk::DynamicState::eScissor};
    auto dynamic_state_info =
        vk::PipelineDynamicStateCreateInfo{}.setDynamicStates(dynamic_states);

    auto pipeline_rendering_info =
        vk::PipelineRenderingCreateInfo{}
            .setColorAttachmentCount(1)
            .setColorAttachmentFormats(desc.out_attachment_format)
            .setDepthAttachmentFormat(vk::Format::eD32Sfloat);

    auto pipeline_info = vk::GraphicsPipelineCreateInfo{}
                             .setStages(shader_stage_infos)
                             .setPVertexInputState(&vertex_input_state_info)
                             .setPInputAssemblyState(&input_assembly_state_info)
                             .setPTessellationState(nullptr)
                             .setPViewportState(&viewport_state_info)
                             .setPRasterizationState(&rasterisation_state_info)
                             .setPMultisampleState(&multisample_state_info)
                             .setPDepthStencilState(&depth_stencil_state)
                             .setPColorBlendState(&colour_blend_state_info)
                             .setPDynamicState(&dynamic_state_info)
                             .setLayout(pipeline_layout)
                             .setPNext(&pipeline_rendering_info);

    auto [res, pipelines] =
        device.device().createGraphicsPipelines(nullptr, pipeline_info);
    check_result(res, std::source_location::current(), true);

    for (auto module : modules) {
        device.device().destroyShaderModule(module);
    }

    return Pipeline{pipelines.back(), pipeline_layout};
}

Image GPUResources::m_create_image(const Device& device,
                                   const ImageDesc& desc) {
    auto image_info =
        vk::ImageCreateInfo{}
            .setImageType(vk::ImageType::e2D)
            .setFormat(desc.format)
            .setExtent(desc.extent)
            .setMipLevels(desc.mip_levels)
            .setArrayLayers(1)
            .setSamples(vk::SampleCountFlagBits::e1)
            .setTiling(vk::ImageTiling::eOptimal)
            .setUsage(desc.usages)
            .setSharingMode(vk::SharingMode::eExclusive)
            // undefined means texels are discard upon first transition, this is
            // perfectly fine as the initial texels aren't needed
            .setInitialLayout(vk::ImageLayout::eUndefined);

    VmaAllocationCreateInfo allocation_create_info{};
    allocation_create_info.preferredFlags =
        VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT;
    allocation_create_info.usage = desc.memory_usage;
    allocation_create_info.flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT;
    allocation_create_info.priority = 1.0;
    VkImage image;
    VmaAllocation allocation;
    auto image_create_info = static_cast<VkImageCreateInfo>(image_info);
    // probably don't need alloc info for this
    vmaCreateImage(device.allocator(), &image_create_info,
                   &allocation_create_info, &image, &allocation, nullptr);
    if (allocation == nullptr) {
        effect::log_err("Failed to allocate image!",
                        std::source_location::current(), true);
    }

    auto subresource_range = vk::ImageSubresourceRange{}
                                 .setAspectMask(desc.aspect_mask)
                                 .setBaseArrayLayer(0)
                                 .setBaseMipLevel(0)
                                 .setLayerCount(1)
                                 .setLevelCount(desc.mip_levels);
    auto image_view_info = vk::ImageViewCreateInfo{}
                               .setViewType(vk::ImageViewType::e2D)
                               .setImage(image)
                               .setFormat(desc.format)
                               .setComponents(vk::ComponentSwizzle::eIdentity)
                               .setSubresourceRange(subresource_range);
    auto view = device.device().createImageView(image_view_info);
    return {desc.name,
            image,
            view,
            allocation,
            {desc.extent.width, desc.extent.height},
            subresource_range,
            desc.format,
            {.create_info = image_create_info,
             .allocation_info = allocation_create_info,
             .view_info = image_view_info}};
}

BufferAllocation effect::renderer::vulkan::allocate_vk_buffer(
    const Device& device, std::string_view buffer_name, BufferType buffer_type,
    const BufferAllocationInfo& allocation_info, size_t item_size) {

    auto info = allocation_info;
    info.buffer_info.size =
        256u * ((info.buffer_info.size * item_size + 255u) / 256u);

    BufferAllocation allocation{};
    VkBuffer buffer{};
    auto alloc_res = vmaCreateBuffer(
        device.allocator(), &info.buffer_info, &info.allocation_info, &buffer,
        &allocation.allocation, &allocation.allocation_info);

    allocation.host_visible = true;

    // Don't know if it is slower to check carefully before hand or fail the
    // allocations and continue
    if (allocation.allocation == nullptr) {
        allocation.host_visible = false;
        if (buffer_type == BufferType::eStaging) {
            effect::log_err(
                std::format("({}) Failed to allocate staging buffer! {}",
                            buffer_name, string_VkResult(alloc_res)),
                std::source_location::current(), true);
        }
        info.allocation_info.flags ^=
            VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
        alloc_res = vmaCreateBuffer(
            device.allocator(), &info.buffer_info, &info.allocation_info,
            &buffer, &allocation.allocation, &allocation.allocation_info);
    }
    if (allocation.allocation == nullptr) {
        effect::log_err(std::format("({}) Failed to allocate buffer! {}",
                                    buffer_name, string_VkResult(alloc_res)),
                        std::source_location::current(), true);
    }

    allocation.buffer = static_cast<vk::Buffer>(buffer);
    return allocation;
}

UnmanagedBuffer GPUResources::m_create_buffer(const Device& device,
                                              const BufferDesc& desc) {
    vk::BufferUsageFlags buffer_usages{};
    VmaAllocationCreateInfo allocation_create_info{};
    switch (desc.type) {
    case BufferType::eVertex:
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eStorageBuffer |
                        vk::BufferUsageFlagBits::eShaderDeviceAddress |
                        vk::BufferUsageFlagBits::eTransferSrc;
        break;
    case BufferType::eIndex:
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eIndexBuffer |
                        vk::BufferUsageFlagBits::eTransferSrc;
        break;
    case BufferType::eStaging:
        allocation_create_info.requiredFlags |=
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
        buffer_usages = vk::BufferUsageFlagBits::eTransferSrc |
                        vk::BufferUsageFlagBits::eTransferDst;
        break;
    case BufferType::eGeneral:
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eStorageBuffer |
                        vk::BufferUsageFlagBits::eShaderDeviceAddress |
                        vk::BufferUsageFlagBits::eTransferSrc;
        break;
    case BufferType::eUniform:
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eUniformBuffer |
                        vk::BufferUsageFlagBits::eTransferSrc;
        break;
    [[unlikely]]
    default:
        effect::log_err(
            std::format("({}), Invalid buffer type received! Got: {}",
                        desc.name, static_cast<int>(desc.type)),
            std::source_location::current(), true);
    }

    allocation_create_info.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    allocation_create_info.preferredFlags =
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT |
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
    allocation_create_info.flags |=
        VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;

    auto buffer_create_info = vk::BufferCreateInfo{}
                                  .setSize(desc.initial_size * desc.item_size)
                                  .setSharingMode(vk::SharingMode::eExclusive)
                                  .setUsage(buffer_usages);
    VkBufferCreateInfo create_info = buffer_create_info;

    BufferAllocationInfo buffer_alloc_info{
        .buffer_info = create_info, .allocation_info = allocation_create_info};
    auto buffer_allocation = allocate_vk_buffer(
        device, desc.name, desc.type, buffer_alloc_info, desc.item_size);

    return UnmanagedBuffer{std::string(desc.name),
                           buffer_allocation.buffer,
                           buffer_allocation.allocation,
                           buffer_allocation.allocation_info,
                           desc.type,
                           buffer_alloc_info,
                           buffer_allocation.host_visible,
                           desc.item_size};
}

Sampler GPUResources::m_create_sampler(const Device& device,
                                       const SamplerDesc& desc) {
    auto sampler_info =
        vk::SamplerCreateInfo{} // What to do when more fragments than texels
            .setMagFilter(desc.mag_filter)
            // what to do when more texels than fragments
            .setMinFilter(desc.min_filter)
            .setMipmapMode(desc.mip_filter)
            .setAddressModeU(vk::SamplerAddressMode::eClampToBorder)
            .setAddressModeV(vk::SamplerAddressMode::eClampToBorder)
            .setAddressModeW(vk::SamplerAddressMode::eClampToBorder)
            .setMipLodBias(0)
            // don't think it makes sense for a draw image
            .setAnisotropyEnable(false)
            .setMaxAnisotropy(0)
            .setCompareEnable(false)
            .setCompareOp(vk::CompareOp::eNever)
            .setMinLod(0)
            .setMaxLod(0)
            .setBorderColor(vk::BorderColor::eFloatOpaqueBlack)
            .setUnnormalizedCoordinates(false);
    auto sampler = device.device().createSampler(sampler_info);
    if (sampler == nullptr) {
        effect::log_err("Unable to create sampler",
                        std::source_location::current(), true);
    }

    return Sampler{sampler};
}

DescriptorSet
GPUResources::m_create_descriptor_set(const Device& device,
                                      const DescriptorSetDesc& desc) {
    auto layout = device.device().createDescriptorSetLayout(desc.layout_info);
    return DescriptorSet{
        .set = nullptr,
        .layout = layout,
    };
}
