#include "effect_vulkan/data/render_data.hpp"
#include "effect_vulkan/device/device.hpp"

using namespace effect::renderer::vulkan;

void RenderData::destroy(const Device& device) {
    for (auto& [key, buffer] : buffers) {
        buffer.destroy(device);
    }
    for (auto& [key, image] : images) {
        image.destroy(device);
    }
    for (auto& [key, sampler] : samplers) {
        device.device().destroySampler(sampler);
    }
    for (auto& [key, set] : descriptor_sets) {
        set.destroy(device);
    }
    for (auto& [key, pipeline] : pipelines) {
        pipeline.destroy(device);
    }
}
