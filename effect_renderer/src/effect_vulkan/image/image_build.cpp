#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "vulkan/vulkan.hpp"

using namespace effect::renderer::vulkan;

Image Image::build(const Device& device, const ImageDesc& desc) {
    auto image_info =
        vk::ImageCreateInfo{}
            .setImageType(vk::ImageType::e2D)
            .setFormat(desc.format)
            .setExtent(desc.extent)
            .setMipLevels(desc.mip_levels)
            .setArrayLayers(1)
            .setSamples(vk::SampleCountFlagBits::e1)
            .setTiling(vk::ImageTiling::eOptimal)
            .setUsage(desc.usages)
            .setSharingMode(vk::SharingMode::eExclusive)
            // undefined means texels are discard upon first transition, this is
            // perfectly fine as the initial texels aren't needed
            .setInitialLayout(vk::ImageLayout::eUndefined);

    VmaAllocationCreateInfo allocation_create_info{};
    allocation_create_info.preferredFlags =
        VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT;
    allocation_create_info.usage = desc.memory_usage;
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
                                 .setAspectMask(desc.aspect_mask)
                                 .setBaseArrayLayer(0)
                                 .setBaseMipLevel(0)
                                 .setLayerCount(1)
                                 .setLevelCount(desc.mip_levels);
    auto image_view_info = vk::ImageViewCreateInfo{}
                               .setViewType(vk::ImageViewType::e2D)
                               .setImage(image)
                               .setFormat(desc.format)
                               .setComponents(vk::ComponentSwizzle::eIdentity)
                               .setSubresourceRange(subresource_range);
    auto view = device.device().createImageView(image_view_info);
    return {desc.name,
            image,
            view,
            allocation,
            {desc.extent.width, desc.extent.height},
            subresource_range,
            desc.format,
            {.create_info = image_create_info,
             .allocation_info = allocation_create_info,
             .view_info = image_view_info}};
}
