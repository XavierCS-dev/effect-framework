#include "VkBootstrap.h"
#include "effect/debug/logger.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include "effect_vulkan/swapchain/swapchain_builder.h"
#include <cmath>
#include <exception>
#include <print>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

Swapchain SwapchainBuilder::build(const Device& device) {
    auto surface_format = vk::SurfaceFormatKHR{
        swapchain_format, vk::ColorSpaceKHR::eSrgbNonlinear};
    auto swapchain_builder =
        vkb::SwapchainBuilder{device.physical_device(), device.device(),
                              surface}
            .set_desired_format(surface_format)
            .set_desired_present_mode(
                static_cast<VkPresentModeKHR>(present_mode))
            .set_desired_extent(extent.width, extent.height)
            .add_image_usage_flags(VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT)
            .build();
    if (!swapchain_builder.has_value()) {
        effect::log_err(std::format("Failed to build swapchain: {}",
                                    swapchain_builder.error().message()),
                        std::source_location::current(), true);
    }
    auto vkb_swapchain = swapchain_builder.value();
    auto swapchain = vkb_swapchain.swapchain;
    auto r_image_views = vkb_swapchain.get_image_views();
    if (!r_image_views.has_value()) {
        effect::log_err(
            std::format("Failed to create swapchain image views: {}",
                        r_image_views.error().message()),
            std::source_location::current(), true);
    }
    auto r_images = vkb_swapchain.get_images();
    if (!r_images.has_value()) {
        effect::log_err(std::format("Failed to create swapchain images: {}",
                                    r_images.error().message()),
                        std::source_location::current(), true);
    }

    auto images = std::vector<vk::Image>{};
    auto image_views = std::vector<vk::ImageView>{};
    for (auto image : r_images.value()) {
        images.push_back(static_cast<vk::Image>(image));
    }
    for (auto view : r_image_views.value()) {
        image_views.push_back(static_cast<vk::ImageView>(view));
    }
    auto semaphore_info = vk::SemaphoreCreateInfo{};
    std::vector<vk::Semaphore> render_semaphores{};
    for (size_t i = 0; i < images.size(); ++i) {
        render_semaphores.emplace_back(
            device.device().createSemaphore(semaphore_info));
    }
    std::array<vk::Semaphore, FRAMES_IN_FLIGHT> acquire_semaphores{};
    for (uint64_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        acquire_semaphores[i] = device.device().createSemaphore(semaphore_info);
    }

    return {swapchain, swapchain_format, surface_format,    surface,
            images,    image_views,      render_semaphores, acquire_semaphores,
            extent,    present_mode};
}
