#ifndef EFFECT_VULKAN_SWAPCHAIN_H
#define EFFECT_VULKAN_SWAPCHAIN_H

#include "images.h"
#include "physical_size.h"
#include "vk_mem_alloc.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

struct VulkanSwapchain {
    vk::SwapchainKHR swapchain;
    vk::Format image_format;
    std::vector<vk::Image> images;
    std::vector<vk::ImageView> image_views;
    vk::Extent2D extent;
    vk::PresentModeKHR present_mode;

    void recreate_swapchain(const VulkanHandles& handles, SDL_Window* window,
                            VmaAllocator allocator);
    void cleanup_swapchain(const VulkanHandles& handles,
                           VmaAllocator allocator);
};

class VulkanSwapchainBuilder {
  public:
    VulkanSwapchainBuilder&
    set_window_dimensions(vk::Extent2D window_dimensions);
    VulkanSwapchainBuilder& set_present_mode(vk::PresentModeKHR present_mode);
    VulkanSwapchainBuilder& set_surface(vk::SurfaceKHR surface);
    VulkanSwapchain build(vk::Device device, vk::PhysicalDevice physical_device,
                          VmaAllocator allocator);

    vk::Extent2D window_dimensions{800, 600};
    vk::PresentModeKHR present_mode{vk::PresentModeKHR::eFifo};
    vk::SurfaceKHR surface{nullptr};
};

} // namespace effect

#endif
