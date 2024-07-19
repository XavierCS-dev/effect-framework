#ifndef EFFECT_IMAGES_H
#define EFFECT_IMAGES_H

#include "vma_implementation.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

struct Image {
    vk::Image image{nullptr};
    vk::ImageView image_view{nullptr};
    vk::Extent3D extent{800, 600, 1};
    vk::Format format{vk::Format::eR16G16B16A16Sfloat};
    VmaAllocation allocation{nullptr};

    Image &set_image(vk::Image image);
    Image &set_image_view(vk::ImageView image_view);
    Image &set_extent(vk::Extent3D extent);
    Image &set_format(vk::Format format);
    Image &set_allocation(VmaAllocation allocation);
};

} // namespace effect

#endif
