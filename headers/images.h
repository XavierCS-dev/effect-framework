#ifndef EFFECT_IMAGES_H
#define EFFECT_IMAGES_H

#include "vk_mem_alloc.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

struct Image {
    vk::Image image{nullptr};
    vk::ImageView image_view{nullptr};
    vk::Extent3D extent{800, 600, 1};
    vk::Format format{vk::Format::eR16G16B16A16Sfloat};
    VmaAllocation allocation{nullptr};
};

class ImageBuilder {
  public:
    VmaAllocator allocator{nullptr};
    vk::Device device{nullptr};
    vk::ImageUsageFlags usage_flags{vk::ImageUsageFlagBits::eTransferSrc |
                                    vk::ImageUsageFlagBits::eTransferDst |
                                    vk::ImageUsageFlagBits::eStorage |
                                    vk::ImageUsageFlagBits::eColorAttachment};
    VmaAllocationCreateInfo allocation_info{
        .usage = VMA_MEMORY_USAGE_GPU_ONLY,
        .requiredFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT};
    vk::Format format{vk::Format::eR16G16B16A16Sfloat};
    vk::Extent3D extent{800, 600, 1};
    vk::ImageAspectFlags aspect_flags{vk::ImageAspectFlagBits::eColor};

    ImageBuilder &set_handles(VmaAllocator allocator, vk::Device device);
    ImageBuilder &set_usage_flags(vk::ImageUsageFlags flags);
    ImageBuilder &set_allocation_info(VmaAllocationCreateInfo info);
    ImageBuilder &set_format(vk::Format format);
    ImageBuilder &set_extent(vk::Extent3D extent);
    ImageBuilder &set_aspect_flags(vk::ImageAspectFlags flags);

    effect::Image build();
};

} // namespace effect

#endif
