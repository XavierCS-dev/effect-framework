#include "effect_assets/image/image_data.hpp"
#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/graphics_pipeline.hpp"
#include "vulkan/vulkan.hpp"
#include <cmath>
#include <format>
#include <span>
#include <vulkan/vulkan_to_string.hpp>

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

ImageID GPUResources::create_image(const ImageDesc& desc) {
    auto image = build_image(desc);
    ImageID id = {.idx = m_images.insert(std::move(image))};
    update_descriptors(id, desc.capabilities);
    return id;
}

ImageID GPUResources::create_texture(const TextureDesc& desc) {
    return create_image({.memory_usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
                         .mip_levels = desc.mip_levels,
                         .aspect_mask = vk::ImageAspectFlagBits::eColor,
                         .capabilities = {ImageCapabilities::Sampled},
                         .format = desc.format,
                         .extent = desc.extent});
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

void GPUResources::write_texture(const assets::ImageData& src, ImageID dst,
                                 bool generate_mips) {
    auto image_r = m_images.get(dst.idx);
    auto& image = image_r.value();
    m_transfer_queue.transfer_image(
        m_device,
        std::span(src.data(), src.height() * src.width() * src.channels() *
                                  src.channel_byte_depth()),
        image, vk::ImageLayout::eUndefined,
        vk::ImageLayout::eShaderReadOnlyOptimal);
    if (generate_mips) {
        m_transfer_queue.generate_mips(m_device, image,
                                       vk::ImageLayout::eShaderReadOnlyOptimal);
    }
}

void GPUResources::resize_image(const ImageID& image, vk::Extent3D extent) {

    m_deferred_resizes.push_back([this, image = image, extent = extent]() {
        auto image_data = m_images.get(image.idx);
        if (!image_data) {
            effect::log_err(
                std::format(
                    "Invalid image id requested for resize: idx: {}, gen: {}",
                    image.idx.index, image.idx.generation),
                std::source_location::current(), true);
        }
        auto desc = ImageDesc{
            .memory_usage = image_data->memory_usage,
            .mip_levels = image_data->mip_levels,
            .aspect_mask = image_data->aspect,
            .capabilities = image_data->capabilities,
            .format = image_data->format,
            .extent = extent,
        };
        free_image(*image_data);
        *image_data = build_image(desc);
        update_descriptors(image, image_data->capabilities);
    });
}

void GPUResources::execute_deferred_operations() {
    m_device.wait_idle();
    for (auto& resize : m_deferred_resizes) {
        resize();
    }
    m_deferred_resizes.clear();
    for (auto& deletion : m_deletion_queue) {
        deletion();
    }
    m_deletion_queue.clear();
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
    m_deletion_queue.push_back([this, id = id]() {
        auto pipeline = m_pipelines.pop(id.idx).value();
        free_pipeline(pipeline);
    });
}

void GPUResources::destroy_image(const ImageID& id) {
    m_deletion_queue.push_back([this, id = id]() {
        auto image = m_images.pop(id.idx).value();
        free_image(image);
    });
}

void GPUResources::destroy_buffer(const BufferID& id) {
    m_deletion_queue.push_back([this, id = id]() {
        auto buffer = m_buffers.pop(id.idx).value();
        free_buffer(buffer);
    });
}

void GPUResources::destroy_sampler(const SamplerID& id) {
    m_deletion_queue.push_back([this, id = id]() {
        auto sampler = m_samplers.pop(id.idx).value();
        free_sampler(sampler);
    });
}
