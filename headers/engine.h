#ifndef EFFECT_ENGINE_H
#define EFFECT_ENGINE_H

#include "SDL3/SDL_video.h"
#include "frame_data.h"
#include "queue_data.h"
#include "vulkan_handles.h"
#include "vulkan_swapchain.h"

namespace effect {

constexpr unsigned int FRAME_BUFFERING = 2;

class Engine2D {
  public:
    Engine2D(VulkanHandles handles, VulkanSwapchain swapchain,
             SDL_Window *window,
             std::array<FrameData, FRAME_BUFFERING> frame_data)
        : handles{handles}, swapchain{swapchain}, window{window},
          frame_data{frame_data} {};
    void run();
    void draw();
    void cleanup();

  private:
    VulkanHandles handles;
    VulkanSwapchain swapchain;
    SDL_Window *window;
    std::array<FrameData, FRAME_BUFFERING> frame_data;
};

} // namespace effect

#endif
