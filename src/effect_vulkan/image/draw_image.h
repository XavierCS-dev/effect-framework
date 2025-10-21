#ifndef EFFECT_VULKAN_DRAW_IMAGE_H
#define EFFECT_VULKAN_DRAW_IMAGE_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/device/device.h"
#include "vk_mem_alloc.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {
class DrawImage {
  public:
    GETTER_REF(sampler)
    GETTER(format)
    GETTER(image_view)
    GETTER(image)
    GETTER(extent)

    DrawImage(vk::Image image, vk::ImageView image_view, vk::Sampler sampler,
              VmaAllocation allocation, vk::Extent2D extent,
              vk::ImageSubresourceRange subresource_range, vk::Format format)
        : m_image{image}, m_image_view{image_view}, m_sampler{sampler},
          m_allocation{allocation}, m_extent{extent},
          m_subresource_range{subresource_range}, m_format{format} {}

    void destroy(const Device& device);

  private:
    vk::Image m_image{};
    vk::ImageView m_image_view{};
    vk::Sampler m_sampler{};
    VmaAllocation m_allocation{};
    vk::Extent2D m_extent{};
    vk::ImageSubresourceRange m_subresource_range{};
    vk::Format m_format{};
};
} // namespace effect::api::vulkan

#endif
