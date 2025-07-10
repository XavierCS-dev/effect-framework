#ifndef EFFECT_VULKAN_DEVICE_H
#define EFFECT_VULKAN_DEVICE_H

#include "effect/descriptors/image_descriptors.h"
#include "effect/descriptors/input_attachment_descriptor.h"
#include "effect/descriptors/pipeline_descriptors.h"
#include "effect/descriptors/queue_descriptors.h"
#include "effect/descriptors/swapchain_descriptors.h"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/image/image.h"
#include "effect_vulkan/image/input_attachment.h"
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
    Device(vk::Device device, vk::PhysicalDevice physical_device,
           vkb::Device vkb_device, VmaAllocator allocator,
           vk::SurfaceKHR surface, DescriptorPool descriptor_pool)
        : m_device{device}, m_physical_device{physical_device},
          m_vkb_device{vkb_device}, m_allocator{allocator}, m_surface{surface},
          m_descriptor_pool{descriptor_pool} {}

    Pipeline create_pipeline(GraphicsPipelineDesc desc);
    Swapchain create_swapchain(SwapchainDesc swapchain_desc, Queue& queue);
    Queue create_queue(QueueDesc desc);
    Image create_image(ImageDesc desc);
    InputAttachment create_input_attachment(Image image,
                                            InputAttachmentDesc desc);
    void create_buffer();

    void destroy();
    void destroy_swapchain(Swapchain& swapchain);
    void destroy_queue(Queue& queue);
    void destroy_image(Image& image);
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
