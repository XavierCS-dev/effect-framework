#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/depth_image.hpp"
#include "effect_vulkan/texture/sampler.hpp"
#include "vulkan/vulkan.hpp"

using namespace effect::renderer::vulkan;

/* Image DepthImage::build_image(const Device& device,
                              const DepthImageDesc& desc) {
    return Image::build(
        device,
        ImageDesc{.name = desc.name,
                  .memory_usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
                  .mip_levels = 1,
                  .aspect_mask = vk::ImageAspectFlagBits::eDepth,
                  .usages = vk::ImageUsageFlagBits::eDepthStencilAttachment |
                            vk::ImageUsageFlagBits::eInputAttachment,
                  .format = vk::Format::eD32Sfloat,
                  .extent = {desc.extent.width, desc.extent.height, 1}});
}

Sampler
DepthImage::build_sampler(const Device& device,
                          [[maybe_unused]] const DepthImageSamplerDesc& desc) {
    return Sampler::build(device,
                          {.min_filter = vk::Filter::eNearest,
                           .mag_filter = vk::Filter::eNearest,
                           .mip_filter = vk::SamplerMipmapMode::eNearest});
} */
