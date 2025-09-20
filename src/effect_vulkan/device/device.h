#ifndef EFFECT_VULKAN_DEVICE_H
#define EFFECT_VULKAN_DEVICE_H

#include "effect/descriptors/image_descriptors.h"
#include "effect/descriptors/pipeline_descriptors.h"
#include "effect/descriptors/queue_descriptors.h"
#include "effect/descriptors/render_attachment_descriptors.h"
#include "effect/descriptors/swapchain_descriptors.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/image/image.h"
#include "effect_vulkan/image/render_attachment.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include "vma.h"
#include <VkBootstrap.h>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class Device {
  public:
    GETTER_PRIVATE(device)

    Device(vk::Device device, vk::PhysicalDevice physical_device,
           vkb::Device vkb_device, VmaAllocator allocator,
           vk::SurfaceKHR surface, DescriptorPool descriptor_pool)
        : m_device{device}, m_physical_device{physical_device},
          m_vkb_device{vkb_device}, m_allocator{allocator}, m_surface{surface},
          m_descriptor_pool{descriptor_pool} {}

    Pipeline create_pipeline(GraphicsPipelineDesc desc);
    Swapchain create_swapchain(SwapchainDesc swapchain_desc, Queue& queue);
    Queue create_queue(QueueDesc desc);
    RenderAttachment create_render_attachment(RenderAttachmentDesc desc);
    void create_buffer();
    // textures will just basically be an image with a sampler.
    void create_texture();

    void destroy();
    void destroy_swapchain(Swapchain& swapchain);
    void destroy_queue(Queue& queue);
    void destroy_pipeline(Pipeline& pipeline);

  private:
    vk::Device m_device;
    vk::PhysicalDevice m_physical_device;
    vkb::Device m_vkb_device;
    VmaAllocator m_allocator;
    std::optional<vk::SurfaceKHR> m_surface{};
    DescriptorPool m_descriptor_pool;
};

} // namespace effect::api::vulkan

#endif
