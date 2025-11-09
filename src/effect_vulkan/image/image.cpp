#include "effect_vulkan/image/image.h"

using namespace effect::api::vulkan;

void Image::destroy(const Device& device) {
    device.device().destroyImageView(m_image_view);
    vmaDestroyImage(device.allocator(), m_image, m_allocation);
}
