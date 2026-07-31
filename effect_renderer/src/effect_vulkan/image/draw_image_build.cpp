#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/draw_image.hpp"
#include "effect_vulkan/texture/sampler.hpp"
#include "vulkan/vulkan.hpp"

using namespace effect::renderer::vulkan;

Image DrawImage::build_image(const Device& device, const DrawImageDesc& desc) {
    return Image::build(
        device,
        ImageDesc{.name = desc.name,
                  .memory_usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
                  .mip_levels = 1,
                  .aspect_mask = vk::ImageAspectFlagBits::eColor,
                  .usages = vk::ImageUsageFlagBits::eColorAttachment |
                            vk::ImageUsageFlagBits::eInputAttachment |
                            vk::ImageUsageFlagBits::eTransientAttachment,
                  .format = vk::Format::eB8G8R8A8Srgb,
                  .extent = {desc.extent.width, desc.extent.height, 1}});
}

Sampler DrawImage::build_sampler(const Device& device,
                                 const DrawImageSamplerDesc& desc) {

    return Sampler::build(
        device, SamplerDesc{.min_filter = desc.filter,
                            .mag_filter = desc.filter,
                            .mip_filter = vk::SamplerMipmapMode::eNearest});
}
