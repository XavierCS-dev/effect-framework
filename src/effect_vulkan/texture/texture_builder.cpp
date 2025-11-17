#include "effect_vulkan/image/image_builder.h"
#include "effect_vulkan/texture/texture.h"
#include "effect_vulkan/texture/texture_builder.h"

using namespace effect::api::vulkan;

Texture TextureBuilder::build(const Device& device) {
    auto image = ImageBuilder{}
                     .set_aspect_mask(vk::ImageAspectFlagBits::eColor)
                     .set_format(format)
                     .set_memory_usage(VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE)
                     .set_usages(vk::ImageUsageFlagBits::eTransferDst |
                                 vk::ImageUsageFlagBits::eSampled)
                     .set_extent({extent.width, extent.height, 1})
                     .build(device);

    auto sampler_info =
        vk::SamplerCreateInfo{} // What to do when more fragments than texels
            .setMagFilter(filtering)
            // what to do when more texels than fragments
            .setMinFilter(filtering)
            .setMipmapMode(vk::SamplerMipmapMode::eNearest)
            .setAddressModeU(vk::SamplerAddressMode::eClampToEdge)
            .setAddressModeV(vk::SamplerAddressMode::eClampToEdge)
            .setAddressModeW(vk::SamplerAddressMode::eClampToEdge)
            .setMipLodBias(0)
            .setAnisotropyEnable(true)
            .setMaxAnisotropy(anisotropy_enable ? 16.0 : 1.0)
            .setCompareEnable(false)
            .setCompareOp(vk::CompareOp::eNever)
            .setMinLod(0)
            .setMaxLod(0)
            .setBorderColor(vk::BorderColor::eFloatOpaqueBlack)
            .setUnnormalizedCoordinates(false);
    auto sampler = device.device().createSampler(sampler_info);

    return {std::move(image), sampler};
}
