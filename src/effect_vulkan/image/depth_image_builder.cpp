#include "effect_vulkan/image/depth_image_builder.h"
#include "vk_mem_alloc.h"
#include <print>
#include <vulkan/vulkan_enums.hpp>

using namespace effect::api::vulkan;

DepthImage DepthImageBuilder::build(const Device& device) {
    auto format = vk::Format::eD32Sfloat;
    auto image_info =
        vk::ImageCreateInfo{}
            .setImageType(vk::ImageType::e2D)
            .setFormat(format)
            .setExtent({extent.width, extent.height, 1})
            .setMipLevels(1)
            .setArrayLayers(1)
            .setSamples(vk::SampleCountFlagBits::e1)
            .setTiling(vk::ImageTiling::eOptimal)
            .setUsage(vk::ImageUsageFlagBits::eDepthStencilAttachment |
                      vk::ImageUsageFlagBits::eSampled)
            .setSharingMode(vk::SharingMode::eExclusive)
            // undefined means texels are discard upon first transition, this is
            // perfectly fine as the initial texels aren't needed
            .setInitialLayout(vk::ImageLayout::eUndefined);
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

    VmaAllocationCreateInfo allocation_create_info{};
    allocation_create_info.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    allocation_create_info.flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT;
    allocation_create_info.priority = 1.0;
    VkImage image;
    VmaAllocation allocation;
    auto image_create_info = static_cast<VkImageCreateInfo>(image_info);
    // probably don't need alloc info for this
    vmaCreateImage(device.allocator(), &image_create_info,
                   &allocation_create_info, &image, &allocation, nullptr);
    if (allocation == nullptr) {
        std::println("DrawImageBuilder::build(): Failed to allocate image!");
        std::abort();
    }

    auto subresource_range = vk::ImageSubresourceRange{}
                                 .setAspectMask(vk::ImageAspectFlagBits::eDepth)
                                 .setBaseArrayLayer(0)
                                 .setBaseMipLevel(0)
                                 .setLayerCount(1)
                                 .setLevelCount(1);
    auto image_view_info = vk::ImageViewCreateInfo{}
                               .setViewType(vk::ImageViewType::e2D)
                               .setImage(image)
                               .setFormat(format)
                               .setComponents(vk::ComponentSwizzle::eIdentity)
                               .setSubresourceRange(subresource_range);
    auto view = device.device().createImageView(image_view_info);
    return {image, view, sampler, allocation, extent, subresource_range,
            format};
}
