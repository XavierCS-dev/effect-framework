#include "VkBootstrap.h"
#include "effect_common/debug/logger.hpp"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "effect_vulkan/util/util.hpp"
#include "vulkan/vulkan.hpp"
#include <cstdint>
#include <print>
#include <source_location>
#include <unistd.h>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

using namespace effect::renderer::vulkan;

void Swapchain::destroy(const Device& device, const Instance& instance) {
    auto vk_device = device.device();
    for (auto semaphore : m_render_semaphores) {
        vk_device.destroySemaphore(semaphore);
    }

    for (auto semaphore : m_acquire_semaphores) {
        vk_device.destroySemaphore(semaphore);
    }
    for (auto view : m_image_views) {
        vk_device.destroyImageView(view);
    }
    vk_device.destroySwapchainKHR(m_swapchain);
    instance.instance().destroySurfaceKHR(m_surface);
}

// Incrementing the current frame and performing modulo is the responsiblity of
// the renderer
void Swapchain::next_image(const Device& device, Frame& frame,
                           uint64_t current_frame) {
    // Won't wait on the timeline semaphore here..not the responsibility of the
    // swapchain!

    while (true) {
        auto [r_next_img, next_img] = device.device().acquireNextImageKHR(
            m_swapchain, UINT64_MAX, m_acquire_semaphores[current_frame]);
        if (r_next_img == vk::Result::eErrorOutOfDateKHR) {
            recreate_swapchain(device, m_extent);
        } else if (r_next_img != vk::Result::eSuboptimalKHR) {
            check_result(r_next_img, std::source_location::current(), true);
            m_current_image = next_img;
            break;
        } else {
            m_current_image = next_img;
            break;
        }
    }

    frame.acquire_semaphore = m_acquire_semaphores[current_frame];
    frame.render_semaphore = m_render_semaphores[m_current_image];
    frame.swapchain_image_view = m_image_views[m_current_image];
    frame.swapchain_image = m_images[m_current_image];
}

void Swapchain::present(const Queue& queue, const Device& device) {

    // Cannot transition the image here, as it must be in a cmd buffer which
    // needs to be submitted!

    auto present_info =
        vk::PresentInfoKHR{}
            .setWaitSemaphores(m_render_semaphores[m_current_image])
            .setSwapchains(m_swapchain)
            .setImageIndices(m_current_image);
    auto present_result = queue.queue().presentKHR(&present_info);

    if (present_result == vk::Result::eSuboptimalKHR) {
        recreate_swapchain(device, m_extent);
    } else {
        vulkan::check_result(present_result, std::source_location::current(),
                             true);
    }
}

void Swapchain::recreate_swapchain(const Device& device, vk::Extent2D extent) {
    // does not account for the format changing...
    // note: minimising needs to be handled by whoever owns the window and event
    // loop
    auto vk_device = device.device();
    for (auto view : m_image_views) {
        vk_device.destroyImageView(view);
    }
    vk_device.destroySwapchainKHR(m_swapchain);
    auto swapchain_builder =
        vkb::SwapchainBuilder{device.physical_device(), vk_device, m_surface}
            .set_desired_format(m_surface_format)
            .set_desired_present_mode(
                static_cast<VkPresentModeKHR>(m_present_mode))
            .set_desired_extent(extent.width, extent.height)
            .add_image_usage_flags(VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT)
            .build();
    if (!swapchain_builder.has_value()) {
        effect::log_err(std::format("Failed to recreate swapchain!: {}",
                                    swapchain_builder.error().message()),
                        std::source_location::current(), true);
    }
    auto vkb_swapchain = swapchain_builder.value();
    m_swapchain = vkb_swapchain.swapchain;
    // cannot be decomposed
    auto r_image_views = vkb_swapchain.get_image_views();
    if (!r_image_views.has_value()) {
        effect::log_err(
            std::format("Failed to recreate swapchain image views: {}",
                        r_image_views.error().message()),
            std::source_location::current(), true);
    }
    auto r_images = vkb_swapchain.get_images();
    if (!r_images.has_value()) {
        effect::log_err(std::format("Failed to recreate swapchain images: {}",
                                    r_images.error().message()),
                        std::source_location::current(), true);
    }
    auto c_image_views = r_image_views.value();
    auto c_images = r_images.value();

    m_images.clear();
    m_image_views.clear();
    m_images.reserve(c_images.size());
    m_image_views.reserve(c_image_views.size());

    for (auto image : c_images) {
        m_images.push_back(static_cast<vk::Image>(image));
    }

    for (auto view : c_image_views) {
        m_image_views.push_back(static_cast<vk::ImageView>(view));
    }
    m_extent = vkb_swapchain.extent;
}

void Swapchain::resize_swapchain(const Device& device, vk::Extent2D extent) {
    recreate_swapchain(device, extent);
}
