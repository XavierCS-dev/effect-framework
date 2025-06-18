#ifndef EFFECT_VULKAN_SWAPCHAIN_BUILDER_H
#define EFFECT_VULKAN_SWAPCHAIN_BUILDER_H

#include "effect/descriptors/swapchain_descriptors.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {

class SwapchainBuilder {
  public:
    SETTER(SwapchainDesc, desc, desc)
    SETTER(vk::SurfaceKHR, surface, surface)
    SwapchainDesc desc{};
    vk::SurfaceKHR surface{};

    Swapchain build(vk::Device device, vk::PhysicalDevice physical_device,
                    vk::Queue queue);
};

} // namespace effect::api::vulkan

#endif
