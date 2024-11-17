#ifndef EFFECT_WINDOWING_SCREEN_H
#define EFFECT_WINDOWING_SCREEN_H

/*
The Screen class

Will contain the window and the swapchain and all closely related items.
At a high level, the screen will manage the swapchain, including rebuilding it
when necessary. It will also manage presenting and the current image, etc.
The screen will also contain the current image to be drawn to.

*/

#include "SDL3/SDL_video.h"
#include "frame_data.h"
#include "images.h"
#include "vulkan_swapchain.h"
#include <vulkan/vulkan_structs.hpp>
namespace effect {

constexpr unsigned int FRAME_BUFFERING = 2;

class Screen {
  public:
    Screen() {};
    Screen(SDL_Window *window, VulkanSwapchain swapchain,
           std::array<FrameData, FRAME_BUFFERING> frame_data,
           effect::Image draw_image)
        : window{window}, swapchain{swapchain}, frame_data{frame_data},
          draw_image{draw_image} {};

    SDL_Window *get_window() { return window; };
    VulkanSwapchain &get_swapchain() { return swapchain; };
    effect::Image get_draw_image() { return draw_image; };
    std::array<FrameData, FRAME_BUFFERING> &get_frame_data() {
        return frame_data;
    };

    FrameData &get_current_frame() {
        return frame_data[frame_number % FRAME_BUFFERING];
    };

    void increment_frame();

    void destroy();

  private:
    SDL_Window *window{nullptr};
    VulkanSwapchain swapchain{};
    std::array<FrameData, FRAME_BUFFERING> frame_data{};
    effect::Image draw_image{};
    uint32_t frame_number{0};
};
} // namespace effect

#endif
