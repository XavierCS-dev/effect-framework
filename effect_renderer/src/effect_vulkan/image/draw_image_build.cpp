#include "effect_vulkan/image/draw_image.hpp"

using namespace effect::renderer::vulkan;

Image DrawImage::get_image_only(const Device& device, uint32_t width,
                                uint32_t height) {
    return Image::build(
        ImageDesc{.device = device,
                  .memory_usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
                  .mip_levels = 1,
                  .aspect_mask = vk::ImageAspectFlagBits::eColor,
                  .usages = vk::ImageUsageFlagBits::eColorAttachment |
                            vk::ImageUsageFlagBits::eInputAttachment |
                            vk::ImageUsageFlagBits::eTransientAttachment,
                  .format = vk::Format::eR8G8B8A8Srgb,
                  .extent = {width, height, 1}});
}

DrawImage DrawImage::build(const DrawImageDesc& desc) {
    auto image =
        get_image_only(desc.device, desc.extent.width, desc.extent.height);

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
    auto sampler = desc.device.device().createSampler(sampler_info);
    return {std::move(image), sampler};
}
