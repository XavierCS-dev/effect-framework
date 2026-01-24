#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/image/image_builder.h"
#include <vulkan/vulkan_core.h>

using namespace effect::api::vulkan;

Image ImageBuilder::build(const Device& device) {
    auto image_info =
        vk::ImageCreateInfo{}
            .setImageType(vk::ImageType::e2D)
            .setFormat(format)
            .setExtent(extent)
            .setMipLevels(mip_levels)
            .setArrayLayers(1)
            .setSamples(vk::SampleCountFlagBits::e1)
            .setTiling(vk::ImageTiling::eOptimal)
            .setUsage(usages)
            .setSharingMode(vk::SharingMode::eExclusive)
            // undefined means texels are discard upon first transition, this is
            // perfectly fine as the initial texels aren't needed
            .setInitialLayout(vk::ImageLayout::eUndefined);

    VmaAllocationCreateInfo allocation_create_info{};
    allocation_create_info.preferredFlags =
        VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT;
    allocation_create_info.usage = memory_usage;
    allocation_create_info.flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT;
    allocation_create_info.priority = 1.0;
    VkImage image;
    VmaAllocation allocation;
    auto image_create_info = static_cast<VkImageCreateInfo>(image_info);
    // probably don't need alloc info for this
    vmaCreateImage(device.allocator(), &image_create_info,
                   &allocation_create_info, &image, &allocation, nullptr);
    if (allocation == nullptr) {
        effect::log_err("Failed to allocate image!",
                        std::source_location::current(), true);
    }

    auto subresource_range = vk::ImageSubresourceRange{}
                                 .setAspectMask(aspect_mask)
                                 .setBaseArrayLayer(0)
                                 .setBaseMipLevel(0)
                                 .setLayerCount(1)
                                 .setLevelCount(mip_levels);
    auto image_view_info = vk::ImageViewCreateInfo{}
                               .setViewType(vk::ImageViewType::e2D)
                               .setImage(image)
                               .setFormat(format)
                               .setComponents(vk::ComponentSwizzle::eIdentity)
                               .setSubresourceRange(subresource_range);
    auto view = device.device().createImageView(image_view_info);
    return {image,
            view,
            allocation,
            {extent.width, extent.height},
            subresource_range,
            format};
}
