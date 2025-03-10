#include "image_builder.h"
#include "vk_mem_alloc.h"
#include <print>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

Image ImageBuilder::build(vk::Device device, VmaAllocator allocator) {
    auto image_info = vk::ImageCreateInfo{}
                          .setFlags(this->create_flags)
                          .setImageType(this->image_type)
                          .setFormat(this->format)
                          .setExtent(this->extent)
                          .setMipLevels(this->mip_levels)
                          .setArrayLayers(this->array_layers)
                          .setSamples(this->sample_flags)
                          .setTiling(this->tiling)
                          .setUsage(this->usage_flags)
                          .setSharingMode(this->sharing_mode)
                          .setQueueFamilyIndices(this->queue_family_indices)
                          .setInitialLayout(this->layout);
    auto image_info_c = static_cast<VkImageCreateInfo>(image_info);
    VmaAllocationCreateInfo alloc_create_info{};
    alloc_create_info.usage = VMA_MEMORY_USAGE_AUTO;
    alloc_create_info.flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT;
    vk::Image image;
    VmaAllocation allocation;
    VmaAllocationInfo allocation_info;
    vmaCreateImage(allocator, &image_info_c, &alloc_create_info,
                   reinterpret_cast<VkImage*>(&image), &allocation,
                   &allocation_info);

    auto subresource_range = vk::ImageSubresourceRange{}
                                 .setAspectMask(this->aspect_mask)
                                 .setBaseArrayLayer(this->base_array_layer)
                                 .setBaseMipLevel(this->base_mip_level)
                                 .setLayerCount(this->array_layers)
                                 .setLevelCount(this->mip_levels);
    auto subresource_layers = vk::ImageSubresourceLayers{}
                                  .setBaseArrayLayer(this->base_array_layer)
                                  .setLayerCount(this->array_layers)
                                  .setAspectMask(this->aspect_mask)
                                  .setAspectMask(this->aspect_mask);

    auto view_info = vk::ImageViewCreateInfo{}
                         .setFlags(this->view_flags)
                         .setImage(image)
                         .setViewType(this->view_type)
                         .setFormat(this->format)
                         .setComponents(this->view_components)
                         .setSubresourceRange(subresource_range);
    vk::ImageView view{};
    try {
        view = device.createImageView(view_info);
    } catch (...) {
        std::println("ImageBuilder::build(): Failed to create image view");
        abort();
    }
    return Image{image,           view,
                 this->layout,    allocation,
                 allocation_info, subresource_layers};
}
