#include "effect_vulkan/texture/sampler.hpp"

using namespace effect::renderer::vulkan;

void Sampler::destroy(const Device& device) {
    device.device().destroySampler(m_sampler);
}
