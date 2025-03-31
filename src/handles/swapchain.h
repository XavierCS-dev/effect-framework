#ifndef EFFECT_SWAPCHAIN_H
#define EFFECT_SWAPCHAIN_H

#include "command_pool.h"
#include "image.h"
#include "util_macros.h"
#include "vma.h"
#include "vulkan_handles.h"
#include <cstdint>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class Swapchain {
  public:
    GETTER(image_format)
    GETTER(extent)
    GETTER(present_mode)
    GETTER_VEC(images)
    GETTER_VEC(image_views)

    Swapchain(vk::SwapchainKHR swapchain, vk::Format image_format,
              std::vector<vk::Image> images,
              std::vector<vk::ImageView> image_views,
              std::vector<vk::Semaphore> semaphores, vk::Extent2D extent,
              vk::PresentModeKHR present_mode)
        : m_swapchain{swapchain}, m_image_format{image_format},
          m_images{images}, m_image_views{image_views},
          m_semaphores{semaphores}, m_extent{extent},
          m_present_mode{present_mode} {}

    uint32_t next_image(VulkanHandles& handles, CommandPool& pool,
                        uint32_t frame);
    void present(VulkanHandles& handles,
                 std::span<vk::Semaphore> wait_semaphores, uint32_t image);
    void recreate_swapchain(VulkanHandles& handles, SDL_Window* window);

    void to_transfer_dst(CommandPool& pool, uint32_t image);
    void to_present(CommandPool& pool, uint32_t image);

    void copy_image_to_swapchain(Image& src, CommandPool& pool,
                                 uint32_t swapchain_index);

    void destroy(VulkanHandles& handles);

    vk::ImageView view(uint32_t index);

  private:
    vk::SwapchainKHR m_swapchain;
    vk::Format m_image_format;
    std::vector<vk::Image> m_images;
    std::vector<vk::ImageView> m_image_views;
    std::vector<vk::Semaphore> m_semaphores;
    vk::Extent2D m_extent;
    vk::PresentModeKHR m_present_mode;
};

} // namespace effect

#endif
