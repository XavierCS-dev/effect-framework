#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include <algorithm>

using namespace effect::renderer::vulkan;
using namespace effect::renderer;

void GPUResources::destroy(const Device& device) {
    for (auto& buffer : m_buffers) {
        buffer.destroy(device);
    }
    for (auto& image : m_images) {
        image.destroy(device);
    }
    for (auto& sampler : m_samplers) {
        sampler.destroy(device);
    }
    for (auto& set : m_descriptor_sets) {
        set.destroy(device);
    }
    for (auto& pipeline : m_pipelines) {
        pipeline.destroy(device);
    }
}

PipelineHandle GPUResources::create_pipeline(const PipelineDesc& desc) {
    auto pipeline = Pipeline::build(m_device, desc);
    return {.idx = m_pipelines.insert(std::move(pipeline))};
}

ImageHandle GPUResources::create_image(const ImageDesc& desc) {
    auto image = Image::build(m_device, desc);
    return {.idx = m_images.insert(std::move(image))};
}

BufferHandle GPUResources::create_buffer(const BufferDesc& desc) {
    auto buffer = UnmanagedBuffer::build(m_device, desc);
    return {.idx = m_buffers.insert(std::move(buffer))};
}

SamplerHandle GPUResources::create_sampler(const SamplerDesc& desc) {
    auto sampler = Sampler::build(m_device, desc);
    return {.idx = m_samplers.insert(std::move(sampler))};
}

DescriptorSetHandle
GPUResources::create_descriptor_set(const DescriptorSetDesc& desc) {
    auto set = DescriptorSet::build(m_device, desc);
    return {.idx = m_descriptor_sets.insert(std::move(set))};
}

void GPUResources::destroy_pipeline(const PipelineHandle& handle) {
    auto& pipeline = m_pipelines.get(handle.idx).value();
    pipeline.destroy(m_device);
}

void GPUResources::destroy_image(const ImageHandle& handle) {

    auto& image = m_images.get(handle.idx).value();
    image.destroy(m_device);
}

void GPUResources::destroy_buffer(const BufferHandle& handle) {
    auto& buffer = m_buffers.get(handle.idx).value();
    buffer.destroy(m_device);
}

void GPUResources::destroy_sampler(const SamplerHandle& handle) {
    auto& sampler = m_samplers.get(handle.idx).value();
    sampler.destroy(m_device);
}

void GPUResources::destroy_descriptor_set(const DescriptorSetHandle& handle) {
    auto& descriptor_set = m_descriptor_sets.get(handle.idx).value();
    descriptor_set.destroy(m_device);
}
