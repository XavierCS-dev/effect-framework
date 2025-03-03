#ifndef EFFECT_IMAGE_BUILDER_H
#define EFFECT_IMAGE_BUILDER_H

#include "image.h"
#include "vk_mem_alloc.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class ImageBuilder {

    ImageBuilder& set_create_flags(vk::ImageCreateFlags flags);
    ImageBuilder& set_image_type(vk::ImageType type);
    ImageBuilder& set_format(vk::Format format);
    ImageBuilder& set_extent(vk::Extent3D extent);
    ImageBuilder& set_mip_levels(uint32_t level_count);
    ImageBuilder& set_array_layers(uint32_t layer_count);
    ImageBuilder& set_sample_flags(vk::SampleCountFlagBits flags);
    ImageBuilder& set_tiling(vk::ImageTiling tiling);
    ImageBuilder& set_usage_flags(vk::ImageUsageFlags flags);
    ImageBuilder& set_sharing_mode(vk::SharingMode sharing_mode);
    ImageBuilder& set_queue_family_indices(std::span<uint32_t> indices);
    ImageBuilder& set_layout(vk::ImageLayout layout);
    ImageBuilder& set_view_type(vk::ImageViewType view_type);
    ImageBuilder& set_aspect_mask(vk::ImageAspectFlags flags);
    ImageBuilder& set_base_mip_level(uint32_t level);
    ImageBuilder& set_base_array_layer(uint32_t layer);

    Image build(vk::Device device, VmaAllocator allocator);

    vk::ImageCreateFlags create_flags{};
    vk::ImageType image_type{};
    vk::Format format{};
    vk::Extent3D extent{};
    uint32_t mip_levels{};
    uint32_t array_layers{};
    vk::SampleCountFlagBits sample_flags{};
    vk::ImageTiling tiling{};
    vk::ImageUsageFlags usage_flags{};
    vk::SharingMode sharing_mode{};
    std::span<uint32_t> queue_family_indices{};
    vk::ImageLayout layout{};
    vk::ImageViewType view_type{};
    vk::ImageAspectFlags aspect_mask{};
    uint32_t base_mip_level{};
    uint32_t base_array_layer{};
};

} // namespace effect

#endif
