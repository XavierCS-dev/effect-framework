#include "effect_vulkan/image/depth_image_builder.h"
#include "effect_vulkan/image/image_builder.h"
#include "vk_mem_alloc.h"
#include <print>
#include <vulkan/vulkan_enums.hpp>

using namespace effect::api::vulkan;

DepthImage DepthImageBuilder::build(const Device& device) {

    auto image =
        ImageBuilder{}
            .set_aspect_mask(vk::ImageAspectFlagBits::eDepth)
            .set_format(vk::Format::eD32Sfloat)
            .set_memory_usage(VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE)
            .set_usages(vk::ImageUsageFlagBits::eDepthStencilAttachment |
                        vk::ImageUsageFlagBits::eSampled)
            .set_extent({extent.width, extent.height, 1})
            .build(device);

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
