#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/draw_image.hpp"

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

vk::Sampler DrawImage::build_sampler(const Device& device,
                                     const DrawImageSamplerDesc& desc) {
    auto sampler_info =
        vk::SamplerCreateInfo{} // What to do when more fragments than texels
            .setMagFilter(desc.filter)
            // what to do when more texels than fragments
            .setMinFilter(desc.filter)
            .setMipmapMode(vk::SamplerMipmapMode::eNearest)
            .setAddressModeU(vk::SamplerAddressMode::eClampToBorder)
            .setAddressModeV(vk::SamplerAddressMode::eClampToBorder)
            .setAddressModeW(vk::SamplerAddressMode::eClampToBorder)
            .setMipLodBias(0)
            // don't think it makes sense for a draw image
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
        effect::log_err("Unable to create draw image sampler",
                        std::source_location::current(), true);
    }
    return sampler;
}
