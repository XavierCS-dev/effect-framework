#ifndef EFFECT_ENGINE_H
#define EFFECT_ENGINE_H

#include "SDL3/SDL_video.h"
#include "frame_data.h"
#include "vulkan_handles.h"
#include "vulkan_swapchain.h"

constexpr unsigned int FRAME_BUFFERING = 2;

namespace effect {

class Engine2D {
  public:
    Engine2D(VulkanHandles handles, VulkanSwapchain swapchain,
             SDL_Window *window, std::array<FrameData, 2> frame_data)
        : handles{handles}, swapchain{swapchain}, window{window},
          frame_data{frame_data} {};
    void run();
    void draw();
    void cleanup();

  private:
    VulkanHandles handles;
    VulkanSwapchain swapchain;
    SDL_Window *window;
    std::array<FrameData, 2> frame_data;
};

} // namespace effect

#endif
