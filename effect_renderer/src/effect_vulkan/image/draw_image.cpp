#include "effect_vulkan/image/draw_image.h"
#include "effect_vulkan/image/draw_image_builder.h"
#include "effect_vulkan/image/image_builder.h"
#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
#include <utility>

using namespace effect::api::vulkan;

void DrawImage::destroy(const Device& device) {
    device.device().destroySampler(m_sampler);
    m_image.destroy(device);
}

void DrawImage::resize(const Device& device, uint32_t width, uint32_t height) {
    m_image.destroy(device);
    auto new_image = DrawImageBuilder::get_image_only(device, width, height);
    std::swap(m_image, new_image);
}
