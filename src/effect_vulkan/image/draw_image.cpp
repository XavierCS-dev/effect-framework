#include "effect_vulkan/image/draw_image.h"
#include "vk_mem_alloc.h"

using namespace effect::api::vulkan;

void DrawImage::destroy(const Device& device) {
    device.device().destroySampler(m_sampler);
    device.device().destroyImageView(m_image_view);
    vmaDestroyImage(device.allocator(), m_image, m_allocation);
}
