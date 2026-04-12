#include "effect_vulkan/image/depth_image.hpp"

using namespace effect::renderer::vulkan;

Image DepthImage::get_image_only(const Device& device, uint32_t width,
                                 uint32_t height) {
    return Image::build(
        ImageDesc{.device = device,
                  .memory_usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
                  .mip_levels = 1,
                  .aspect_mask = vk::ImageAspectFlagBits::eDepth,
                  .usages = vk::ImageUsageFlagBits::eDepthStencilAttachment |
                            vk::ImageUsageFlagBits::eInputAttachment,
                  .format = vk::Format::eD32Sfloat,
                  .extent = {width, height, 1}});
}

DepthImage DepthImage::build(const DepthImageDesc& desc) {
    auto image =
        get_image_only(desc.device, desc.extent.width, desc.extent.height);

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
    auto sampler = desc.device.device().createSampler(sampler_info);
    return {std::move(image), sampler};
}
