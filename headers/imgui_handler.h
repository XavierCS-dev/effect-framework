#ifndef EFFECT_IMGUI_HANDLER_H
#define EFFECT_IMGUI_HANDLER_H

#include "SDL3/SDL_video.h"
#include "queue_data.h"
#include "vulkan_handles.h"
#include "vulkan_swapchain.h"
#include <vulkan/vulkan.hpp>

namespace effect {
struct ImGuiHandler {
    vk::DescriptorPool pool{};
    static ImGuiHandler init(const VulkanHandles &handles,
                             const VulkanSwapchain &swapchain,
                             const QueueData &graphics_queue,
                             SDL_Window *window);
};

class ImGuiHandlerBuilder {};

} // namespace effect

#endif
