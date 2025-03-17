#ifndef EFFECT_VULKAN_SWAPCHAIN_H
#define EFFECT_VULKAN_SWAPCHAIN_H

#include "util_macros.h"
#include "vk_mem_alloc.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

struct Swapchain {
    vk::SwapchainKHR swapchain;
    vk::Format image_format;
    std::vector<vk::Image> images;
    std::vector<vk::ImageView> image_views;
    vk::Extent2D extent;
    vk::PresentModeKHR present_mode;

    void get_image(int index);
    void recreate_swapchain(const VulkanHandles& handles, SDL_Window* window,
                            VmaAllocator allocator);
    void cleanup_swapchain(const VulkanHandles& handles);
    void destroy(VulkanHandles& handles);
};

class SwapchainBuilder {
  public:
    SETTER(vk::Extent2D, window_dimensions, dimensions)
    SETTER(vk::PresentModeKHR, present_mode, mode)
    SETTER(bool, hdr, enable)

    Swapchain build(VulkanHandles& handles);

    vk::Extent2D window_dimensions{1280, 720};
    vk::PresentModeKHR present_mode{vk::PresentModeKHR::eFifo};
    bool hdr{};
};

} // namespace effect

#endif
