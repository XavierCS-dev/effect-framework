#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include <algorithm>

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
