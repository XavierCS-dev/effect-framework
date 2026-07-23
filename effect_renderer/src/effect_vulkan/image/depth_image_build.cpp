#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/depth_image.hpp"

using namespace effect::renderer::vulkan;

Image DepthImage::build_image(const Device& device,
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

vk::Sampler
DepthImage::build_sampler(const Device& device,
                          [[maybe_unused]] const DepthImageSamplerDesc& desc) {
    auto sampler_info =
        vk::SamplerCreateInfo{}
            .setMagFilter(vk::Filter::eNearest)
            .setMinFilter(vk::Filter::eNearest)
            .setMipmapMode(vk::SamplerMipmapMode::eNearest)
            .setAddressModeU(vk::SamplerAddressMode::eClampToEdge)
            .setAddressModeV(vk::SamplerAddressMode::eClampToEdge)
            .setAddressModeW(vk::SamplerAddressMode::eClampToEdge)
            .setMipLodBias(0)
            .setAnisotropyEnable(false)
            .setMaxAnisotropy(0)
            .setCompareEnable(false)
            .setCompareOp(vk::CompareOp::eNever)
            .setMinLod(0)
            .setMaxLod(0)
            .setBorderColor(vk::BorderColor::eFloatOpaqueBlack)
            .setUnnormalizedCoordinates(false);
    auto sampler = device.device().createSampler(sampler_info);
    if (sampler == nullptr) {
        effect::log_err("Failed to create depth image sampler",
                        std::source_location::current(), true);
    }

    return sampler;
}
