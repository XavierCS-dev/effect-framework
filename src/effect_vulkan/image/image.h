#ifndef EFFECT_VULKAN_IMAGE_H
#define EFFECT_VULKAN_IMAGE_H

#include "effect/util/util_macros.h"
#include "vma.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

namespace effect::api::vulkan {

class Image {
  public:
    GETTER_PRIVATE(allocation)
    GETTER_PRIVATE(allocation_info)
    GETTER_PRIVATE(image)
    GETTER_PRIVATE(view)
    GETTER_PRIVATE(layout)

    Image(VmaAllocation allocation, VmaAllocationInfo allocation_info,
          VmaAllocator allocator, vk::Device device, vk::Image image,
          vk::ImageView view, vk::ImageLayout layout)
        : m_allocation{allocation}, m_allocation_info{allocation_info},
          m_allocator{allocator}, m_device{device}, m_image{image},
          m_view{view}, m_layout{layout} {}

    Image(vk::Image image, vk::ImageView view, vk::ImageLayout layout)
        : m_image{image}, m_view{view}, m_layout{layout} {}

    void destroy();

  private:
    VmaAllocation m_allocation{nullptr};
    VmaAllocationInfo m_allocation_info{};
    VmaAllocator m_allocator{nullptr};
    vk::Device m_device;
    vk::Image m_image;
    vk::ImageView m_view;
    vk::ImageLayout m_layout;
};
} // namespace effect::api::vulkan

#endif
