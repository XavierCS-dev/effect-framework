#ifndef EFFECT_VULKAN_SWAPCHAIN_H
#define EFFECT_VULKAN_SWAPCHAIN_H

#include "effect/descriptors/descriptors.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/image/render_attachment.h"
#include "effect_vulkan/queue/frame.h"
#include "vulkan/vulkan.hpp"
#include <array>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

// Render semaphores: As many as there are swapchain images because the
// rendering is to that particular swapchain image, and there is no way to know
// if it has been presented, ie swapchain images don't necessarly match frames
// in flight
// Acquire / present complete semaphore: as many as there are frames
// in flight, to stop the CPU getting ahead

/*
Steps (swapchain image only):
1. wait on timeline semaphore
2. acquire image, set acquire semaphore
3. transition image with memory barrier to colour attachment optimal
4. draw image, and set wait semaphore to acquire semaphore, and signal semaphore
to render semaphore
5. transition image to present optimal
6. call present, and wait on render semaphore.

Barrier for the swapchain image can be round in the guide or sasche willems
vulkan 1.3 examples. Barriers for swapchain image can be done within the
swapchain.

The render image, will transition between colour attachment optimal and input
attachment (texture source for swapchain image) will have to come up with own
barriers
*/

namespace effect::api::vulkan {

class Swapchain {
  public:
    Swapchain(vk::SwapchainKHR swapchain, vk::Format format,
              vk::SurfaceFormatKHR surface_format, vk::SurfaceKHR surface,
              std::vector<vk::Image> images,
              std::vector<vk::ImageView> image_views,

              std::vector<vk::Semaphore> render_semaphores,
              std::array<vk::Semaphore, FRAMES_IN_FLIGHT> acquire_semaphores,
              vk::Extent2D extent, vk::PresentModeKHR present_mode)
        : m_swapchain{swapchain}, m_format{format},
          m_surface_format{surface_format}, m_surface{surface},
          m_images{images}, m_image_views{image_views},
          m_render_semaphores{render_semaphores},
          m_acquire_semaphores{acquire_semaphores}, m_extent{extent},
          m_present_mode{present_mode} {}

    void destroy(vk::Device device);
    void present(vk::Queue queue);
    void next_image(vk::Device device, vk::PhysicalDevice physical_device,
                    Frame& frame, uint64_t current_frame);
    void recreate_swapchain(vk::Device device,
                            vk::PhysicalDevice physical_device);
    void resize_swapchain(vk::Device device, vk::PhysicalDevice physical_device,
                          vk::Extent2D extent);

  private:
    vk::SwapchainKHR m_swapchain;
    vk::Format m_format;
    vk::SurfaceFormatKHR m_surface_format;
    vk::SurfaceKHR m_surface;
    std::vector<vk::Image> m_images;
    std::vector<vk::ImageView> m_image_views;
    // As many as there are swapchan images
    std::vector<vk::Semaphore> m_render_semaphores{nullptr};
    std::array<vk::Semaphore, FRAMES_IN_FLIGHT> m_acquire_semaphores;
    vk::Extent2D m_extent;
    vk::PresentModeKHR m_present_mode;
    uint32_t m_current_image{0};
};
} // namespace effect::api::vulkan

#endif
