#include "effect_vulkan/swapchain/swapchain_builder.h"
#include "VkBootstrap.h"
#include "effect/descriptors/descriptors.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include <print>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

Swapchain SwapchainBuilder::build(vk::Device device,
                                  vk::PhysicalDevice physical_device) {
    vk::Format swapchain_format;
    vk::SurfaceFormatKHR surface_format;
    switch (desc.swapchain_format) {
    case R16G16B16A16SFLOAT:
    case R8G8B8A8SRGB:
    case B8G8R8A8SRGB:
    case D32SFLOAT:
        swapchain_format = vk::Format::eB8G8R8A8Srgb;
        surface_format = vk::SurfaceFormatKHR{
            swapchain_format, vk::ColorSpaceKHR::eSrgbNonlinear};
    }
    VkPresentModeKHR present_mode{};
    switch (desc.present_mode) {
    case VSYNC:
        present_mode = VK_PRESENT_MODE_FIFO_KHR;
        break;
    case UNLOCKED:
        present_mode = VK_PRESENT_MODE_MAILBOX_KHR;
        break;
    }

    auto swapchain_builder =
        vkb::SwapchainBuilder{physical_device, device, surface}
            .set_desired_format(surface_format)
            .set_desired_present_mode(present_mode)
            .set_desired_extent(desc.extent.x, desc.extent.y)
            .add_image_usage_flags(VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT)
            .build();
    if (!swapchain_builder.has_value()) {
        std::println("EFFECT VULKAN: Failed to build swapchain! {}",
                     swapchain_builder.error().message());
        std::abort();
    }
    auto vkb_swapchain = swapchain_builder.value();
    auto swapchain = vkb_swapchain.swapchain;
    auto r_image_views = vkb_swapchain.get_image_views();
    if (!r_image_views.has_value()) {
        std::println(
            "EFFECT VULKAN: Failed to create swapchain image views: {}",
            r_image_views.error().message());
        std::abort();
    }
    auto r_images = vkb_swapchain.get_images();
    if (!r_images.has_value()) {
        std::println("EFFECT VULKAN: Failed to create swapchain imags: {}",
                     r_images.error().message());
        std::abort();
    }
    auto c_image_views = r_image_views.value();
    auto c_images = r_images.value();

    auto convert_image = [](VkImage image) -> vk::Image {
        return static_cast<vk::Image>(image);
    };

    auto convert_image_view = [](VkImageView image_view) -> vk::ImageView {
        return static_cast<vk::ImageView>(image_view);
    };

    auto images = std::vector<vk::Image>{c_images.size()};
    auto image_views = std::vector<vk::ImageView>{c_image_views.size()};
    std::transform(c_images.begin(), c_images.end(), images.begin(),
                   convert_image);
    std::transform(c_image_views.begin(), c_image_views.end(),
                   image_views.begin(), convert_image_view);
    auto semaphore_info = vk::SemaphoreCreateInfo{};
    std::vector<vk::Semaphore> acquire_semaphores{};
    std::vector<vk::Semaphore> render_semaphores{};
    acquire_semaphores.reserve(images.size());
    render_semaphores.reserve(images.size());
    for (size_t i = 0; i < images.size(); ++i) {
        acquire_semaphores.emplace_back(device.createSemaphore(semaphore_info));
        render_semaphores.emplace_back(device.createSemaphore(semaphore_info));
    }

    return {swapchain,
            swapchain_format,
            surface_format,
            images,
            image_views,
            acquire_semaphores,
            render_semaphores,
            {desc.extent.x, desc.extent.y},
            static_cast<vk::PresentModeKHR>(present_mode),
            device};
}
