#ifndef EFFECT_SWAPCHAIN_BUILDER_H
#define EFFECT_SWAPCHAIN_BUILDER_H

#include "swapchain.h"
#include "util_macros.h"
#include "vk_mem_alloc.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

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
