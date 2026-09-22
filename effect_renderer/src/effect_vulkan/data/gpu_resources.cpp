#include "effect_assets/image/image_data.hpp"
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
#include <format>

using namespace effect::renderer::vulkan;
using namespace effect::renderer;

void GPUResources::destroy() {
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

    m_buffers.clear();
    m_images.clear();
    m_samplers.clear();
    m_pipelines.clear();
    m_swapchain_scaled_images.clear();
    m_viewport_scaled_images.clear();
    for (auto& set : m_descriptor_sets) {
        m_device.destroy_descriptor_set(set.set);
        m_device.destroy_descriptor_set_layout(set.layout);
    }
}

BindingSet GPUResources::get_descriptor_set(ImageCapability capability) {
    if (capability >= ImageCapabilities::MaxCapabilities) {
        effect::log_err(std::format("Invalid capability: {}", capability),
                        std::source_location::current(), true);
    }
    return m_descriptor_sets[capability];
}

ImageID GPUResources::create_image(const ImageDesc& desc,
                                   const ImageScaling& scaling) {
    auto desc_info = desc;
    desc_info.extent = get_extent(desc.extent, scaling);
    auto image = build_image(desc_info);
    ImageID id = {.idx = m_images.insert(std::move(image))};
    update_descriptors(id, desc.capabilities);
    if (scaling.mode == ImageScalingMode::eSwapchain) {
        m_swapchain_scaled_images.push_back(
            ScaledImage{.image = id, .scale_factor = scaling.scale_factor});
    } else if (scaling.mode == ImageScalingMode::eViewport) {
        m_viewport_scaled_images.push_back(
            ScaledImage{.image = id, .scale_factor = scaling.scale_factor});
    }

    return id;
}

ImageID GPUResources::create_texture(const TextureDesc& desc) {
    return create_image({.memory_usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
                         .mip_levels = desc.mip_levels,
                         .aspect_mask = vk::ImageAspectFlagBits::eColor,
                         .capabilities = {ImageCapabilities::Sampled},
                         .format = desc.format,
                         .extent = desc.extent},
                        ImageScaling{.mode = ImageScalingMode::eAbsolute});
}

BufferID GPUResources::create_buffer(const BufferDesc& desc) {
    auto buffer = build_buffer(desc);
    return {.idx = m_buffers.insert(std::move(buffer))};
}

SamplerID GPUResources::create_sampler(const SamplerDesc& desc) {
    auto sampler = build_sampler(desc);
    SamplerID id = {.idx = m_samplers.insert(std::move(sampler))};
    update_sampler_set(id);
    return id;
}

vk::Extent3D GPUResources::get_extent(vk::Extent3D extent,
                                      ImageScaling scaling) {
    switch (scaling.mode) {
    case ImageScalingMode::eAbsolute:
        return vk::Extent3D{extent.width, extent.height, extent.depth};
        break;
    case ImageScalingMode::eSwapchain:
        return vk::Extent3D{
            static_cast<uint32_t>(m_swapchain_info.extent.width *
                                  scaling.scale_factor),
            static_cast<uint32_t>(m_swapchain_info.extent.height *
                                  scaling.scale_factor),
            1};
        break;
    case ImageScalingMode::eViewport:
        return vk::Extent3D{
            static_cast<uint32_t>(m_viewport_info.extent.width *
                                  scaling.scale_factor),
            static_cast<uint32_t>(m_viewport_info.extent.height *
                                  scaling.scale_factor),
            1};
        break;
    [[unlikely]]
    default:
        effect::log_err(
            std::format("Invalid scaling mode: {}!",
                        static_cast<uint32_t>(scaling.scale_factor)),
            std::source_location::current(), true);
    };
    // for compilers that are unable to tell all paths are covered
    return {};
}

vk::DeviceAddress GPUResources::get_buffer_address(BufferID buffer) {
    auto buffer_resource = m_buffers.get(buffer.idx);
    if (!buffer_resource) {
        effect::log_err(std::format("Failed to get address for buffer idx: {}, "
                                    "gen: {} !, buffer does not exist",
                                    buffer.idx.index, buffer.idx.generation),
                        std::source_location::current(), true);
    }
    return m_device.get_buffer_address(*buffer_resource);
}

void GPUResources::update_descriptors(
    const ImageID& id, std::span<const ImageCapability> capabilities) {
    auto image = m_images.get(id.idx);
    auto writes = get_image_descriptor_writes();
    for (auto capability : capabilities) {
        auto write = writes[capability];
        write.array_element = id.idx.index;
        write.image_view = image->image_view;
        m_device.update_descriptor_sets(m_descriptor_sets[capability].set,
                                        write);
    }
}

void GPUResources::update_sampler_set(const SamplerID& id) {
    auto sampler = m_samplers.get(id.idx);
    m_device.update_descriptor_sets(
        m_descriptor_sets[ImageCapabilities::Sampled].set,
        DescriptorWriteDesc{
            .type = vk::DescriptorType::eSampler,
            .binding = TextureSetBindings::Sampler,
            .array_element = id.idx.index,
            .image_layout = {},
            .image_view = nullptr,
            .sampler = sampler->sampler,
        });
}

void GPUResources::write_image(const assets::ImageData& src, ImageID dst) {
    auto image_r = m_images.get(dst.idx);
    auto& image = image_r.value();
    m_transfer_queue.transfer_image(
        m_device,
        std::span(src.data(), src.height() * src.width() * src.channels() *
                                  src.channel_byte_depth()),
        image, vk::ImageLayout::eShaderReadOnlyOptimal);
}

PipelineID
GPUResources::create_graphics_pipeline(const GraphicsPipelineDesc& desc) {
    return {.idx = m_pipelines.insert(build_graphics_pipeline(desc))};
}

PipelineID
GPUResources::create_compute_pipeline(const ComputePipelineDesc& desc) {
    return {.idx = m_pipelines.insert(build_compute_pipeline(desc))};
}

void GPUResources::destroy_pipeline(const PipelineID& id) {
    auto pipeline = m_pipelines.pop(id.idx).value();
    free_pipeline(pipeline);
}

void GPUResources::destroy_image(const ImageID& id) {
    auto image = m_images.pop(id.idx).value();
    std::erase_if(m_swapchain_scaled_images, [id = id](auto& val) {
        return val.image.idx.index == id.idx.index &&
               val.image.idx.generation == id.idx.generation;
    });
    std::erase_if(m_viewport_scaled_images, [id = id](auto& val) {
        return val.image.idx.index == id.idx.index &&
               val.image.idx.generation == id.idx.generation;
    });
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

void GPUResources::update_swapchain_scaled_images() {
    for (auto& scaled_image : m_swapchain_scaled_images) {
        auto image = m_images.get(scaled_image.image.idx);
        auto desc = ImageDesc{
            .memory_usage = image->memory_usage,
            .mip_levels = image->mip_levels,
            .aspect_mask = image->aspect,
            .capabilities = image->capabilities,
            .format = image->format,
            .extent = get_extent(
                image->extent,
                ImageScaling{.mode = ImageScalingMode::eSwapchain,
                             .scale_factor = scaled_image.scale_factor}),
        };
        free_image(*image);
        *image = build_image(desc);
        update_descriptors(scaled_image.image, image->capabilities);
    }
}

void GPUResources::update_viewport_scaled_images() {
    for (auto& scaled_image : m_viewport_scaled_images) {
        auto image = m_images.get(scaled_image.image.idx);
        auto desc = ImageDesc{
            .memory_usage = image->memory_usage,
            .mip_levels = image->mip_levels,
            .aspect_mask = image->aspect,
            .capabilities = image->capabilities,
            .format = image->format,
            .extent = get_extent(
                image->extent,
                ImageScaling{.mode = ImageScalingMode::eViewport,
                             .scale_factor = scaled_image.scale_factor}),
        };
        free_image(*image);
        *image = build_image(desc);
        update_descriptors(scaled_image.image, image->capabilities);
    }
}

void GPUResources::set_swapchain_info(const SwapchainInfo& info) {
    bool extent_changed = info.extent.width != m_swapchain_info.extent.width ||
                          info.extent.height != m_swapchain_info.extent.height;
    m_swapchain_info = info;
    if (extent_changed) {
        m_device.wait_idle();
        update_swapchain_scaled_images();
    }
}

void GPUResources::set_viewport_info(const ViewportInfo& info) {
    bool extent_changed = info.extent.width != m_viewport_info.extent.width ||
                          info.extent.height != m_viewport_info.extent.height;
    m_viewport_info = info;
    if (extent_changed) {
        m_device.wait_idle();
        update_viewport_scaled_images();
    }
}
