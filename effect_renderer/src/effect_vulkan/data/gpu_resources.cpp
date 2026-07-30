#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/device/device.hpp"

using namespace effect::renderer::vulkan;

void GPUResources::destroy(const Device& device) {
    for (auto& buffer : m_buffers) {
        buffer.destroy(device);
    }
    for (auto& image : m_images) {
        image.destroy(device);
    }
    for (auto& sampler : m_samplers) {
        device.device().destroySampler(sampler);
    }
    for (auto& set : m_descriptor_sets) {
        set.destroy(device);
    }
    for (auto& pipeline : m_pipelines) {
        pipeline.destroy(device);
    }
}
