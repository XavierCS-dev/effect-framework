#ifndef EFFECT_IMAGE_H
#define EFFECT_IMAGE_H

#include "util_macros.h"
#include "vma.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class ImageWriter;
class DrawImage;
class DepthImage;

class Image {
  public:
    Image(vk::Image image, vk::ImageView image_view,
          vk::ImageLayout image_layout, VmaAllocation allocation,
          VmaAllocationInfo allocation_info,
          vk::ImageSubresourceLayers subresource_layers, vk::Format format,
          vk::ImageUsageFlags usage, vk::PipelineStageFlags2 stage_flags,
          vk::AccessFlags2 access_flags, vk::Extent3D extent)
        : m_image{image}, m_image_view{image_view}, m_layout{image_layout},
          m_format{format}, m_usage{usage}, m_stage_flags{stage_flags},
          m_access_flags{access_flags}, m_allocation{allocation},
          m_allocation_info{allocation_info},

          m_subresource_layers{subresource_layers}, m_extent{extent} {}

    GETTER(image)
    GETTER(image_view)
    GETTER(layout)
    GETTER(allocation)
    GETTER_REF(allocation_info)
    GETTER(subresource_layers)
    GETTER(format)
    GETTER(usage)
    GETTER(stage_flags)
    GETTER(access_flags)
    GETTER(extent)

    void destroy(VulkanHandles& handles, VmaAllocator allocator);

    friend class ImageWriter;
    friend class DrawImage;
    friend class DepthImage;

  private:
    vk::Image m_image;
    vk::ImageView m_image_view;
    vk::ImageLayout m_layout;
    vk::Format m_format;
    vk::ImageUsageFlags m_usage;
    vk::PipelineStageFlags2 m_stage_flags;
    vk::AccessFlags2 m_access_flags;
    VmaAllocation m_allocation;
    VmaAllocationInfo m_allocation_info;
    vk::ImageSubresourceLayers m_subresource_layers;
    vk::Extent3D m_extent;
};

} // namespace effect

#endif
