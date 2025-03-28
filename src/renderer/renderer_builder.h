#ifndef EFFECT_RENDERER_BUILDER_H
#define EFFECT_RENDERER_BUILDER_H

#include "VkBootstrap.h"
#include "command_pool.h"
#include "renderer.h"
#include "renderer_descriptors.h"
#include "swapchain.h"
#include "vma.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan_handles.hpp>
namespace effect {

class RendererBuilder {
  public:
    SETTER(PresentMode, present_mode, mode)
    SETTER(std::string, app_name, name)
    SETTER(vk::SurfaceKHR, surface, surface)
    SETTER(std::array<uint32_t COMMA 2>, window_dimensions, dimensions)
    SETTER(std::array<uint32_t COMMA 2>, render_dimensions, dimensions)

    Renderer build();
    PresentMode present_mode{PresentMode::UNLOCKED};
    std::string app_name{};
    vk::SurfaceKHR surface{nullptr};
    std::array<uint32_t, 2> window_dimensions{1280, 720};
    std::array<uint32_t, 2> render_dimensions{1280, 720};

  private:
    void init_instance();
    void init_handles();
    void init_command_pool();
    void init_swapchain();
    void init_allocator();
    void init_draw_image();

    vkb::Instance instance;
    VulkanHandles m_handles;
    CommandPool m_command_pool;
    Swapchain m_swapchain;
    VmaAllocator m_allocator;
    Image m_draw_image;
};

} // namespace effect

#endif
