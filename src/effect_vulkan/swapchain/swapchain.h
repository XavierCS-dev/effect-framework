#ifndef EFFECT_VULKAN_SWAPCHAIN_H
#define EFFECT_VULKAN_SWAPCHAIN_H

#include "effect/descriptors/descriptors.h"
#include "effect_vulkan/image/colour_attachment.h"
#include "effect_vulkan/swapchain/render_attachment.h"
#include "vulkan/vulkan.hpp"
#include <array>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

/*
1. Wait for Fence A.
2. Acquire next image, signal semaphore A
3. Reset Fence A.
4. Render to image, wait semaphore A, signal semaphore B.
5. Present Image, wait semaphore B, signal Fence A
*/

class Swapchain {
  public:
    Swapchain(vk::SwapchainKHR swapchain, vk::Format format,
              vk::SurfaceFormatKHR surface_format,
              std::vector<vk::Image> images,
              std::vector<vk::ImageView> image_views,

              std::vector<vk::Semaphore> render_semaphores,
              std::array<vk::Semaphore, MAX_FRAMES> acquire_semaphores,
              vk::Extent2D extent, vk::PresentModeKHR present_mode,
              vk::Device device, vk::Queue queue)
        : m_swapchain{swapchain}, m_format{format},
          m_surface_format{surface_format}, m_images{images},
          m_image_views{image_views}, m_render_semaphores{render_semaphores},
          m_acquire_semaphores{acquire_semaphores}, m_extent{extent},
          m_present_mode{present_mode}, m_device{device}, m_queue{queue} {}

    void destroy();
    // USE FENCE AS SIGNAL FENCE WHEN PRESENTING, this fence will be waited on
    // before acquiring next image.
    void present();
    RenderingAttachment next_image();
    void resize();

  private:
    vk::SwapchainKHR m_swapchain;
    vk::Format m_format;
    vk::SurfaceFormatKHR m_surface_format;
    std::vector<vk::Image> m_images;
    std::vector<vk::ImageView> m_image_views;
    // As many as there are swapcha images
    std::vector<vk::Semaphore> m_render_semaphores{nullptr};
    std::array<vk::Semaphore, MAX_FRAMES> m_acquire_semaphores;
    vk::Extent2D m_extent;
    vk::PresentModeKHR m_present_mode;
    vk::Device m_device;
    uint64_t m_frame{0};
    uint32_t m_current_image{0};
    vk::Queue m_queue;
};
} // namespace effect::api::vulkan

#endif
