#ifndef EFFECT_VULKAN_DEVICE_H
#define EFFECT_VULKAN_DEVICE_H

#include "effect_vulkan/queue/queue_data.h"
#include "vma.h"
#include <VkBootstrap.h>
#include <vulkan/vulkan.hpp>

namespace effect::api::vulkan {

class Device {
  private:
    vk::Device device;
    vk::DebugUtilsMessengerEXT debug_messenger;
    vk::PhysicalDevice physical_device;
    vk::SurfaceKHR surface;
    vkb::Device vkb_device;
    QueueData graphics_queue;
    VmaAllocator allocator;

  public:
    void destroy();
};

} // namespace effect::api::vulkan

#endif
