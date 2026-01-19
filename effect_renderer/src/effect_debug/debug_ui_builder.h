#ifndef EFFECT_RENDERER_DEBUG_UI_BUILDER_HPP
#define EFFECT_RENDERER_DEBUG_UI_BUILDER_HPP

#include "effect_renderer/debug/debug_ui.hpp"
#include "effect_renderer/util/util_macros.hpp"
#include "vulkan/vulkan.hpp"
namespace effect::renderer {
class DebugUIBuilder {
  public:
    SETTER(vk::Instance, instance, instance)
    SETTER(vk::PhysicalDevice, device, device)
    SETTER(vk::Device, device, device)
    SETTER(uint32_t, queue_family, family)
    SETTER(vk::Queue, queue, queue)
    SETTER(vk::Format, swapchain_image_format, format)
    SETTER(SDL_Window*, window, window)

    vk::Instance instance;
    vk::PhysicalDevice physical_device;
    vk::Device device;
    uint32_t queue_family;
    vk::Queue queue;
    vk::Format swapchain_image_format;
    SDL_Window* window;

    DebugUI build();

  private:
};
} // namespace effect::renderer

#endif
