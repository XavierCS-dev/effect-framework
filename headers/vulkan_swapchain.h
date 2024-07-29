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
    effect::Image draw_image;
    vk::PresentModeKHR present_mode;

    void recreate_swapchain(const VulkanHandles &handles, SDL_Window *window,
                            VmaAllocator allocator,
                            bool sync_draw_extent_to_window = true);
    void cleanup_swapchain(const VulkanHandles &handles,
                           VmaAllocator allocator);
};

class VulkanSwapchainBuilder {
  public:
    VulkanSwapchainBuilder &
    set_window_dimensions(PhysicalSize window_dimensions);
    VulkanSwapchainBuilder &set_draw_dimensions(PhysicalSize draw_dimensions);
    VulkanSwapchainBuilder &set_sync_draw_extent_to_window(bool sync);
    VulkanSwapchainBuilder &set_present_mode(vk::PresentModeKHR present_mode);
    VulkanSwapchainBuilder &set_handles(vk::Device device,
                                        vk::PhysicalDevice physical_device,
                                        vk::SurfaceKHR surface,
                                        VmaAllocator allocator);
    VulkanSwapchain build();

    PhysicalSize window_dimensions{800, 600};
    /// Dimensions of the surface being drawn to
    PhysicalSize draw_dimensions{800, 600};
    bool sync_draw_extent_to_window{true};
    vk::PresentModeKHR present_mode{vk::PresentModeKHR::eFifo};
    vk::Device device{nullptr};
    vk::PhysicalDevice physical_device{nullptr};
    vk::SurfaceKHR surface{nullptr};
    VmaAllocator allocator{nullptr};
};

} // namespace effect

#endif
