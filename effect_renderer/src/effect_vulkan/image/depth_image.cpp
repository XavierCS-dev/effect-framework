#include "effect_vulkan/image/depth_image.h"
#include "effect_vulkan/image/depth_image_builder.h"
#include <utility>

using namespace effect::api::vulkan;

void DepthImage::destroy(const Device& device) {
    device.device().destroySampler(m_sampler);
    m_image.destroy(device);
}

void DepthImage::resize(const Device& device, uint32_t width, uint32_t height) {

    m_image.destroy(device);
    auto new_image = DepthImageBuilder::get_image_only(device, width, height);

    std::swap(m_image, new_image);
}
