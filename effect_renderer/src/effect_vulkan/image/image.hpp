#ifndef EFFECT_VULKAN_IMAGE_HPP
#define EFFECT_VULKAN_IMAGE_HPP

#include "effect_vulkan/device/device.hpp"
#include "vk_mem_alloc.h"
#include "vulkan/vulkan.hpp"
#include <effect_common/debug/logger.hpp>
#include <effect_common/util/util_macros.hpp>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_structs.hpp>

namespace effect::renderer::vulkan {

class GPUResources;

struct ImageDesc {
    std::string name{};
    VmaMemoryUsage memory_usage{};
    uint32_t mip_levels{};
    vk::ImageAspectFlagBits aspect_mask{};
    vk::ImageUsageFlags usages{};
    vk::Format format{};
    vk::Extent3D extent{};
};

struct ImageInfo {
    VkImageCreateInfo create_info{};
    VmaAllocationCreateInfo allocation_info{};
    vk::ImageViewCreateInfo view_info{};
};

class Image {
  public:
    GETTER(name)
    GETTER(image)
    GETTER(image_view)
    GETTER_REF(extent)
    GETTER(subresource_range)
    GETTER(format)

    Image(std::string_view name, vk::Image image, vk::ImageView image_view,
          VmaAllocation allocation, vk::Extent2D extent,
          vk::ImageSubresourceRange subresource_range, vk::Format format,
          ImageInfo image_info)
        : m_name(name), m_image{image}, m_image_view{image_view},
          m_allocation{allocation}, m_extent{extent},
          m_subresource_range{subresource_range}, m_format{format},
          m_image_info{image_info} {}

    static Image build(const Device& device, const ImageDesc& desc);

    Image(const Image&) = delete;
    Image& operator=(const Image&) = delete;
    Image(Image&& other) noexcept
        : m_name{std::exchange(other.m_name, "")},
          m_image{std::exchange(other.m_image, nullptr)},
          m_image_view{std::exchange(other.m_image_view, nullptr)},
          m_allocation{std::exchange(other.m_allocation, nullptr)},
          m_extent{other.m_extent},
          m_subresource_range(other.m_subresource_range),
          m_format{other.m_format},
          m_image_info{std::move(other.m_image_info)} {}
    Image& operator=(Image&& other) noexcept;
    ~Image() = default;

    void resize(const Device& device, vk::Extent3D new_size);
    void destroy(const Device& device);

  private:
    friend GPUResources;
    std::string m_name{};
    vk::Image m_image{};
    vk::ImageView m_image_view{};
    VmaAllocation m_allocation{};
    vk::Extent2D m_extent{};
    vk::ImageSubresourceRange m_subresource_range{};
    vk::Format m_format{};
    ImageInfo m_image_info{};
    bool m_alive{true};
};

} // namespace effect::renderer::vulkan

#endif
