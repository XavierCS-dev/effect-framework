#ifndef EFFECT_IMAGE_BUILDER_H
#define EFFECT_IMAGE_BUILDER_H

#include "image.h"
#include "util_macros.h"
#include "vk_mem_alloc.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class ImageBuilder {
  public:
    SETTER(vk::ImageCreateFlags, create_flags, flags)
    SETTER(vk::ImageType, image_type, type)
    SETTER(vk::Format, format, format)
    SETTER(vk::Extent3D, extent, extent)
    SETTER(uint32_t, mip_levels, levels)
    SETTER(uint32_t, array_layers, layers)
    SETTER(vk::SampleCountFlagBits, sample_flags, flags)
    SETTER(vk::ImageTiling, tiling, tiling)
    SETTER(vk::ImageUsageFlags, usage_flags, flags)
    SETTER(vk::SharingMode, sharing_mode, sharing_mode)
    SETTER(std::span<uint32_t>, queue_family_indices, indices)
    SETTER(vk::ImageLayout, layout, layout)
    SETTER(vk::ImageViewType, view_type, view_type)
    SETTER(vk::ImageAspectFlags, aspect_mask, flags)
    SETTER(uint32_t, base_mip_level, level)
    SETTER(uint32_t, base_array_layer, layer)
    SETTER(vk::ComponentMapping, view_components, mapping)
    SETTER(vk::ImageViewCreateFlags, view_flags, flags)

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
    vk::ComponentMapping view_components{};
    vk::ImageViewCreateFlags view_flags{};
};

} // namespace effect

#endif
