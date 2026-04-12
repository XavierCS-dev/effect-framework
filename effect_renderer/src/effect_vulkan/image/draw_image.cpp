#include "effect_vulkan/image/draw_image.hpp"
#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
#include <utility>

using namespace effect::renderer::vulkan;

void DrawImage::destroy(const Device& device) {
    device.device().destroySampler(m_sampler);
    m_image.destroy(device);
}

void DrawImage::resize(const Device& device, uint32_t width, uint32_t height) {
    m_image.destroy(device);
    auto new_image = DrawImage::get_image_only(device, width, height);
    std::swap(m_image, new_image);
}
