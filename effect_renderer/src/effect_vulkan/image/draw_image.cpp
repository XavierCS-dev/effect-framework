#include "effect_vulkan/image/draw_image.h"
#include "vk_mem_alloc.h"

using namespace effect::api::vulkan;

void DrawImage::destroy(const Device& device) {
    device.device().destroySampler(m_sampler);
    m_image.destroy(device);
}
