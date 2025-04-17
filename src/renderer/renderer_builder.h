#ifndef EFFECT_RENDERER_BUILDER_H
#define EFFECT_RENDERER_BUILDER_H

#include "VkBootstrap.h"
#include "camera.h"
#include "command_pool.h"
#include "pipeline.h"
#include "renderer.h"
#include "renderer_descriptors.h"
#include "swapchain.h"
#include "vma.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
namespace effect {

class RendererBuilder {
  public:
    SETTER(PresentMode, present_mode, mode)
    SETTER(BlendMode, blend_mode, mode)
    SETTER(std::string, app_name, name)
    SETTER(vk::SurfaceKHR, surface, surface)
    SETTER(std::array<uint32_t COMMA 2>, window_dimensions, dimensions)
    SETTER(std::array<uint32_t COMMA 2>, render_dimensions, dimensions)
    vk::Instance init_instance();

    Renderer build();
    PresentMode present_mode{PresentMode::UNLOCKED};
    BlendMode blend_mode{BlendMode::ALPHA};
    std::string app_name{};
    vk::SurfaceKHR surface{nullptr};
    std::array<uint32_t, 2> window_dimensions{1280, 720};
    std::array<uint32_t, 2> render_dimensions{1280, 720};

  private:
    void init_handles();
    void init_command_pool();
    void init_swapchain();
    void init_allocator();
    void init_draw_image();
    void init_depth_image();
    void init_graphics_pipeline();
    void init_camera();

    bool m_instance_initialised{false};

    std::optional<effect::Instance> m_instance{};
    std::optional<VulkanHandles> m_handles{};
    std::optional<CommandPool> m_command_pool{};
    std::optional<Swapchain> m_swapchain{};
    VmaAllocator m_allocator{};
    std::optional<Image> m_draw_image{};
    std::optional<Image> m_depth_image{};
    std::optional<effect::Pipeline> m_pipeline{};
    std::optional<effect::Camera> m_camera{};
};

} // namespace effect

#endif
