#ifndef EFFECT_VULKAN_SWAPCHAIN_HPP
#define EFFECT_VULKAN_SWAPCHAIN_HPP

#include "effect_common/util/util_macros.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_vulkan/constants.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/queue/queue.hpp"
#include <array>
#include <utility>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::renderer::vulkan {

struct SwapchainDesc {
    const Device& device;
    vk::SurfaceKHR surface{};
    vk::Extent2D extent{};
    vk::Format format{};
    PresentMode present_mode{};
};

struct SwapchainInfo {
    vk::Extent2D extent{};
    vk::Format format{};
};

class Swapchain {
  public:
    GETTER(surface)
    GETTER(extent)
    GETTER(format)
    GETTER(swapchain)

    static consteval ImageUsage present_usage() {
        return ImageUsage{
            .layout = vk::ImageLayout::ePresentSrcKHR,
            .stages = vk::PipelineStageFlagBits2::eColorAttachmentOutput,
            .access = {}};
    }

    static consteval vk::ImageSubresourceRange subresource_range() {
        return vk::ImageSubresourceRange{}
            .setAspectMask(vk::ImageAspectFlagBits::eColor)
            .setBaseArrayLayer(0)
            .setBaseMipLevel(0)
            .setLayerCount(1)
            .setLevelCount(1);
    }

    SwapchainInfo info() { return {.extent = m_extent, .format = m_format}; }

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

    static Swapchain build(const SwapchainDesc& desc);

    Swapchain(const Swapchain&) = delete;
    Swapchain& operator=(const Swapchain&) = delete;
    Swapchain(Swapchain&& other) noexcept
        : m_swapchain{std::exchange(other.m_swapchain, nullptr)},
          m_format{other.m_format}, m_surface_format{other.m_surface_format},
          m_surface{std::exchange(other.m_surface, nullptr)},
          m_images{std::move(other.m_images)},
          m_image_views{std::move(other.m_image_views)},
          m_render_semaphores{std::move(other.m_render_semaphores)},
          m_acquire_semaphores{std::move(other.m_acquire_semaphores)},
          m_extent{other.m_extent}, m_present_mode{other.m_present_mode},
          m_current_image{other.m_current_image} {}
    Swapchain& operator=(Swapchain&&) = delete;
    ~Swapchain() = default;

    void destroy(const Device& device, const Instance& instance);
    void present(const Queue& queue, const Device& device);
    void next_image(const Device& device, Frame& frame, uint64_t current_frame);
    void recreate_swapchain(const Device& device, vk::Extent2D extent);
    void resize_swapchain(const Device& device, vk::Extent2D extent);

  private:
    vk::SwapchainKHR m_swapchain;
    vk::Format m_format;
    vk::SurfaceFormatKHR m_surface_format;
    vk::SurfaceKHR m_surface;
    std::vector<vk::Image> m_images;
    std::vector<vk::ImageView> m_image_views;
    // As many as there are swapchan images
    std::vector<vk::Semaphore> m_render_semaphores;
    std::array<vk::Semaphore, FRAMES_IN_FLIGHT> m_acquire_semaphores;
    vk::Extent2D m_extent;
    vk::PresentModeKHR m_present_mode;
    uint32_t m_current_image{0};
};
} // namespace effect::renderer::vulkan

#endif
