#include "effect_vulkan/image/image_builder.h"
#include "effect/descriptors/descriptors.h"
#include "effect_vulkan/image/image.h"
#include "effect_vulkan/util/util.h"
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

Image ImageBuilder::build(vk::Device device, VmaAllocator allocator) {
    auto create_info =
        vk::ImageCreateInfo{}
            .setImageType(vk::ImageType::e2D)
            .setFormat(effect::api::vulkan::as_vulkan(desc.format))
            .setExtent(effect::api::vulkan::as_vulkan(desc.extent))
            .setMipLevels(1)
            .setArrayLayers(1)
            .setSamples(vk::SampleCountFlagBits::e1)
            .setTiling(vk::ImageTiling::eOptimal)
            .setUsage(effect::api::vulkan::as_vulkan(desc.usage))
            .setSharingMode(vk::SharingMode::eExclusive)
            .setInitialLayout(vk::ImageLayout::eUndefined);
    VmaAllocationCreateInfo allocation_create_info{};
    allocation_create_info.usage = VMA_MEMORY_USAGE_AUTO;
    allocation_create_info.flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT;
    allocation_create_info.priority = 1.0f;

    VkImage image;
    VmaAllocation allocation;
    VmaAllocationInfo allocation_info;
    vmaCreateImage(
        allocator, reinterpret_cast<VkImageCreateInfo*>(&create_info),
        &allocation_create_info, &image, &allocation, &allocation_info);
    auto view_info =
        vk::ImageViewCreateInfo{}
            .setImage(image)
            .setViewType(vk::ImageViewType::e2D)
            .setFormat(effect::api::vulkan::as_vulkan(desc.format))
            .setComponents(vk::ComponentMapping{}
                               .setA(vk::ComponentSwizzle::eA)
                               .setB(vk::ComponentSwizzle::eB)
                               .setG(vk::ComponentSwizzle::eG)
                               .setR(vk::ComponentSwizzle::eR))
            .setSubresourceRange(
                vk::ImageSubresourceRange{}
                    .setAspectMask(desc.usage == effect::ImageUsage::DEPTH
                                       ? vk::ImageAspectFlagBits::eDepth
                                       : vk::ImageAspectFlagBits::eColor)
                    .setBaseMipLevel(0)
                    .setLevelCount(1)
                    .setBaseArrayLayer(0)
                    .setLayerCount(1));
    auto view = device.createImageView(view_info);
    return Image{allocation,
                 allocation_info,
                 allocator,
                 device,
                 image,
                 view,
                 vk::ImageLayout::eUndefined};
}
