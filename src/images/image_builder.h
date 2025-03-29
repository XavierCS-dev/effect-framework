#ifndef EFFECT_IMAGE_BUILDER_H
#define EFFECT_IMAGE_BUILDER_H

#include "image.h"
#include "util_macros.h"
#include "vma.h"
#include "vulkan_handles.h"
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
    SETTER(vk::ImageUsageFlags, usage_flags, flags)
    SETTER(std::span<uint32_t>, queue_family_indices, indices)
    SETTER(uint32_t, queue_family_index, index)
    SETTER(vk::ImageViewType, view_type, view_type)
    SETTER(vk::ImageAspectFlags, aspect_mask, flags)
    SETTER(uint32_t, base_mip_level, level)
    SETTER(uint32_t, base_array_layer, layer)
    SETTER(vk::PipelineStageFlags2, stage_flags, flags)
    SETTER(vk::AccessFlags2, access_flags, flags)

    Image build(VulkanHandles& handles, VmaAllocator allocator);

    vk::ImageCreateFlags create_flags{};
    vk::Extent3D extent{};
    vk::ImageUsageFlags usage_flags{};
    std::span<uint32_t> queue_family_indices{};
    uint32_t queue_family_index{};
    vk::PipelineStageFlags2 stage_flags{};
    vk::AccessFlags2 access_flags{};
    vk::ImageViewType view_type{vk::ImageViewType::e2D};
    vk::ImageAspectFlags aspect_mask{vk::ImageAspectFlagBits::eColor};
    uint32_t base_mip_level{0};
    uint32_t base_array_layer{0};
    uint32_t mip_levels{1};
    uint32_t array_layers{1};
    vk::SampleCountFlagBits sample_flags{vk::SampleCountFlagBits::e1};
    vk::ImageType image_type{vk::ImageType::e2D};
    vk::Format format{vk::Format::eR16G16B16A16Sfloat};
};

} // namespace effect

#endif
