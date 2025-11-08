#include "effect_vulkan/image/depth_image.h"

using namespace effect::api::vulkan;

void DepthImage::destroy(const Device& device) {
    device.device().destroySampler(m_sampler);
    device.device().destroyImageView(m_image_view);
    vmaDestroyImage(device.allocator(), m_image, m_allocation);
}
