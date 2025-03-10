#ifndef EFFECT_IMAGE_H
#define EFFECT_IMAGE_H

#include "util_macros.h"
#include "vk_mem_alloc.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {
class Image {
  public:
    Image(vk::Image image, vk::ImageView image_view,
          vk::ImageLayout image_layout, VmaAllocation allocation,
          VmaAllocationInfo allocation_info,
          vk::ImageSubresourceLayers subresource_layers)
        : m_image{image}, m_image_view{image_view}, m_layout{image_layout},
          m_allocation{allocation}, m_allocation_info{allocation_info},
          m_subresource_layers{subresource_layers} {}

    GETTER(image)
    GETTER(image_view)
    GETTER(layout)
    GETTER(allocation)
    GETTER_REF(allocation_info)
    GETTER(subresource_layers)

  private:
    vk::Image m_image;
    vk::ImageView m_image_view;
    vk::ImageLayout m_layout;
    VmaAllocation m_allocation;
    VmaAllocationInfo m_allocation_info;
    vk::ImageSubresourceLayers m_subresource_layers;
};

} // namespace effect

#endif
