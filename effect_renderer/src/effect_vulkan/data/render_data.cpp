#include "effect_vulkan/data/render_data.hpp"
#include "effect_vulkan/device/device.hpp"

using namespace effect::renderer::vulkan;

void RenderData::destroy(const Device& device) {
    for (auto& buffer : buffers) {
        buffer.destroy(device);
    }
    for (auto& image : images) {
        image.destroy(device);
    }
    for (auto& sampler : samplers) {
        device.device().destroySampler(sampler);
    }
    for (auto& set : descriptor_sets) {
        set.destroy(device);
    }
    for (auto& pipeline : pipelines) {
        pipeline.destroy(device);
    }
}
