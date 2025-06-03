#ifndef EFFECT_VULKAN_SWAPCHAIN_H
#define EFFECT_VULKAN_SWAPCHAIN_H

#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class Swapchain {
  public:
    Swapchain(vk::SwapchainKHR swapchain, vk::Format format,
              vk::SurfaceFormatKHR surface_format,
              std::vector<vk::Image> images,
              std::vector<vk::ImageView> image_views,
              std::vector<vk::Semaphore> acquire_semaphores,
              vk::Fence render_fence, vk::Extent2D extent,
              vk::PresentModeKHR present_mode, vk::Device device)
        : m_swapchain{swapchain}, m_format{format},
          m_surface_format{surface_format}, m_images{images},
          m_image_views{image_views}, m_acquire_semaphores{acquire_semaphores},
          m_render_fence{render_fence}, m_extent{extent},
          m_present_mode{present_mode}, m_device{device} {}

    void destroy();
    void present();
    void next_image();
    void resize();

  private:
    vk::SwapchainKHR m_swapchain;
    vk::Format m_format;
    vk::SurfaceFormatKHR m_surface_format;
    std::vector<vk::Image> m_images;
    std::vector<vk::ImageView> m_image_views;
    std::vector<vk::Semaphore> m_acquire_semaphores;
    vk::Fence
        m_render_fence; // One for now. can add more for reducing latency later
    std::vector<vk::Semaphore> m_render_semaphores;
    vk::Extent2D m_extent;
    vk::PresentModeKHR m_present_mode;
    vk::Device m_device;
};
} // namespace effect::api::vulkan

#endif
