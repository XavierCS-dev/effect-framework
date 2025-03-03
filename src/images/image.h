#ifndef EFFECT_IMAGE_H
#define EFFECT_IMAGE_H

#include "vk_mem_alloc.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {
class Image {
    vk::Image m_image;
    vk::ImageView m_image_view;
    vk::ImageLayout m_layout;
    VmaAllocation allocation;
    VmaAllocationInfo allocation_info;
};

} // namespace effect

#endif
