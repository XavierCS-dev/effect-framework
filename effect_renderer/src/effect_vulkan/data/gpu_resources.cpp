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
        m_destroy_buffer(m_device, buffer);
    }
    for (auto& image : m_images) {
        m_destroy_image(m_device, image);
    }
    for (auto& sampler : m_samplers) {
        m_destroy_sampler(m_device, sampler);
    }
    for (auto& set : m_descriptor_sets) {
        m_destroy_descriptor_set(m_device, set);
    }
    for (auto& pipeline : m_pipelines) {
        m_destroy_pipeline(m_device, pipeline);
    }
}

PipelineHandle GPUResources::create_pipeline(const PipelineDesc& desc) {
    auto pipeline = m_create_pipeline(m_device, desc);
    return {.idx = m_pipelines.insert(std::move(pipeline))};
}

ImageHandle GPUResources::create_image(const ImageDesc& desc) {
    auto image = m_create_image(m_device, desc);
    return {.idx = m_images.insert(std::move(image))};
}

BufferHandle GPUResources::create_buffer(const BufferDesc& desc) {
    auto buffer = m_create_buffer(m_device, desc);
    return {.idx = m_buffers.insert(std::move(buffer))};
}

SamplerHandle GPUResources::create_sampler(const SamplerDesc& desc) {
    auto sampler = m_create_sampler(m_device, desc);
    return {.idx = m_samplers.insert(std::move(sampler))};
}

DescriptorSetHandle
GPUResources::create_descriptor_set(const DescriptorSetDesc& desc) {
    auto set = m_create_descriptor_set(m_device, desc);
    return {.idx = m_descriptor_sets.insert(std::move(set))};
}

void GPUResources::destroy_pipeline(const PipelineHandle& handle) {
    auto pipeline = m_pipelines.pop(handle.idx).value();
    m_destroy_pipeline(m_device, pipeline);
}

void GPUResources::destroy_image(const ImageHandle& handle) {

    auto image = m_images.pop(handle.idx).value();
    m_destroy_image(m_device, image);
}

void GPUResources::destroy_buffer(const BufferHandle& handle) {
    auto buffer = m_buffers.pop(handle.idx).value();
    m_destroy_buffer(m_device, buffer);
}

void GPUResources::destroy_sampler(const SamplerHandle& handle) {
    auto sampler = m_samplers.pop(handle.idx).value();
    m_destroy_sampler(m_device, sampler);
}

void GPUResources::destroy_descriptor_set(const DescriptorSetHandle& handle) {
    auto descriptor_set = m_descriptor_sets.pop(handle.idx).value();
    m_destroy_descriptor_set(m_device, descriptor_set);
}
