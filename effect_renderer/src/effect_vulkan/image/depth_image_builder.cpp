#include "effect_vulkan/image/depth_image_builder.h"
#include "effect_vulkan/image/image_builder.h"
#include "vk_mem_alloc.h"
#include <print>
#include <vulkan/vulkan_enums.hpp>

using namespace effect::api::vulkan;

Image DepthImageBuilder::get_image_only(const Device& device, uint32_t width,
                                        uint32_t height) {
    return ImageBuilder{}
        .set_aspect_mask(vk::ImageAspectFlagBits::eDepth)
        .set_format(vk::Format::eD32Sfloat)
        .set_memory_usage(VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE)
        .set_usages(vk::ImageUsageFlagBits::eDepthStencilAttachment |
                    vk::ImageUsageFlagBits::eSampled)
        .set_extent({width, height, 1})
        .build(device);
}

DepthImage DepthImageBuilder::build(const Device& device) {

    auto image = get_image_only(device, extent.width, extent.height);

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
    return {std::move(image), sampler};
}
