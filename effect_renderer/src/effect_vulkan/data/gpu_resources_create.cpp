#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/pipeline/graphics_pipeline.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "vulkan/vulkan.hpp"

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

Pipeline
GPUResources::build_graphics_pipeline(const GraphicsPipelineDesc& desc) {
    auto pipeline = m_device.create_graphics_pipeline(desc, m_descriptor_sets);
    return pipeline;
}

Pipeline GPUResources::build_compute_pipeline(const ComputePipelineDesc& desc) {
    auto pipeline = m_device.create_compute_pipeline(desc, m_descriptor_sets);
    return pipeline;
}
