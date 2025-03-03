#include "image_builder.h"
#include "vk_mem_alloc.h"
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

ImageBuilder& ImageBuilder::set_create_flags(vk::ImageCreateFlags flags) {
    this->create_flags = flags;
    return *this;
}

ImageBuilder& ImageBuilder::set_image_type(vk::ImageType type) {
    this->image_type = type;
    return *this;
}

ImageBuilder& ImageBuilder::set_format(vk::Format format) {
    this->format = format;
    return *this;
}

ImageBuilder& ImageBuilder::set_extent(vk::Extent3D extent) {
    this->extent = extent;
    return *this;
}

ImageBuilder& ImageBuilder::set_mip_levels(uint32_t level_count) {
    this->mip_levels = level_count;
    return *this;
}

ImageBuilder& ImageBuilder::set_array_layers(uint32_t layer_count) {
    this->array_layers = layer_count;
    return *this;
}

ImageBuilder& ImageBuilder::set_sample_flags(vk::SampleCountFlagBits flags) {
    this->sample_flags = flags;
    return *this;
}

ImageBuilder& ImageBuilder::set_tiling(vk::ImageTiling tiling) {
    this->tiling = tiling;
    return *this;
}

ImageBuilder& ImageBuilder::set_usage_flags(vk::ImageUsageFlags flags) {
    this->usage_flags = flags;
    return *this;
}

ImageBuilder& ImageBuilder::set_sharing_mode(vk::SharingMode sharing_mode) {
    this->sharing_mode = sharing_mode;
    return *this;
}

ImageBuilder&
ImageBuilder::set_queue_family_indices(std::span<uint32_t> indices) {
    this->queue_family_indices = indices;
    return *this;
}

ImageBuilder& ImageBuilder::set_layout(vk::ImageLayout layout) {
    this->layout = layout;
    return *this;
}

ImageBuilder& ImageBuilder::set_view_type(vk::ImageViewType view_type) {
    this->view_type = view_type;
    return *this;
}
ImageBuilder& ImageBuilder::set_aspect_mask(vk::ImageAspectFlags flags) {
    this->aspect_mask = flags;
    return *this;
}
ImageBuilder& ImageBuilder::set_base_mip_level(uint32_t level) {
    this->base_mip_level = level;
    return *this;
}

ImageBuilder& ImageBuilder::set_base_array_layer(uint32_t layer) {
    this->base_array_layer = layer;
    return *this;
}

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
    // Still need to create the image construct and such
    {
        abort();
    }
}
