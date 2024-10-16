#ifndef EFFECT_WINDOWING_SCREEN_BUILDER_H
#define EFFECT_WINDOWING_SCREEN_BUILDER_H

#include "SDL3/SDL_video.h"
#include "descriptors.h"
#include "frame_data.h"
#include "images.h"
#include "queue_data.h"
#include "screen.h"
#include "vulkan_handles.h"
#include "vulkan_swapchain.h"
#include <string>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class ScreenBuilder {
  public:
    vk::Extent2D window_dimensions{800, 600};
    vk::Extent2D render_dimensions{800, 600};
    vk::PresentModeKHR present_mode{vk::PresentModeKHR::eFifo};
    std::string window_name{"Effect Engine"};

    ScreenBuilder &set_window_dimensions(vk::Extent2D window_dimensions);
    ScreenBuilder &set_render_dimensions(vk::Extent2D render_dimensions);
    ScreenBuilder &set_present_mode(vk::PresentModeKHR present_mode);
    ScreenBuilder &set_window_name(std::string window_name);
    Screen build(const VulkanHandles &handles, VmaAllocator allocator,
                 DescriptorAllocator &descriptor_allocator);

  private:
    SDL_Window *window;
    VulkanSwapchain swapchain;
    std::array<FrameData, FRAME_BUFFERING> frame_data;
    effect::Image draw_image;
    QueueData graphics_queue;

    void init_window();
    void init_swapchain(const VulkanHandles &handles, VmaAllocator allocator);
    void init_frame_data(const VulkanHandles &handles);
    void init_draw_image(const VulkanHandles &handles,
                         DescriptorAllocator &descriptor_allocator,
                         VmaAllocator allocator);
};
} // namespace effect

#endif
