#include "effect_vulkan/image/depth_image.hpp"
#include <utility>

using namespace effect::renderer::vulkan;

void DepthImage::destroy(const Device& device) {
    device.device().destroySampler(m_sampler);
    m_image.destroy(device);
}

void DepthImage::resize(const Device& device, uint32_t width, uint32_t height) {

    m_image.resize(device, {width, height, 1});
}
