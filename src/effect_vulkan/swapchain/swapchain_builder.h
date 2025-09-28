#ifndef EFFECT_VULKAN_SWAPCHAIN_BUILDER_H
#define EFFECT_VULKAN_SWAPCHAIN_BUILDER_H

#include "effect/descriptors/swapchain_descriptors.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {

class SwapchainBuilder {
  public:
    SETTER(vk::SurfaceKHR, surface, surface)
    SETTER(vk::Extent2D, extent, extent)
    SETTER(vk::Format, swapchain_format, format)
    SETTER(vk::PresentModeKHR, present_mode, present_mode)

    vk::SurfaceKHR surface{};
    vk::Extent2D extent{};
    vk::Format swapchain_format{};
    vk::PresentModeKHR present_mode{};

    Swapchain build(vk::Device device, vk::PhysicalDevice physical_device,
                    vk::Queue queue);
};

} // namespace effect::api::vulkan

#endif
