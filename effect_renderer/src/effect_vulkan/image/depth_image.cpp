#include "effect_vulkan/image/depth_image.h"

using namespace effect::api::vulkan;

void DepthImage::destroy(const Device& device) {
    device.device().destroySampler(m_sampler);
    m_image.destroy(device);
}
