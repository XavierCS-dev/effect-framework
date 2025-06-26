#include "effect_vulkan/swapchain/swapchain_builder.h"
#include "VkBootstrap.h"
#include "effect/descriptors/descriptors.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include "effect_vulkan/util/util.h"
#include <print>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

Swapchain SwapchainBuilder::build(vk::Device device,
                                  vk::PhysicalDevice physical_device,
                                  vk::Queue queue) {
    vk::Format swapchain_format;
    vk::SurfaceFormatKHR surface_format;
    swapchain_format = effect::api::vulkan::as_vulkan(desc.swapchain_format);
    surface_format = vk::SurfaceFormatKHR{swapchain_format,
                                          vk::ColorSpaceKHR::eSrgbNonlinear};
    VkPresentModeKHR present_mode =
        effect::api::vulkan::as_vulkan(desc.present_mode);

    auto swapchain_builder =
        vkb::SwapchainBuilder{physical_device, device, surface}
            .set_desired_format(surface_format)
            .set_desired_present_mode(present_mode)
            .set_desired_extent(desc.extent.width, desc.extent.height)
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
    std::vector<vk::Semaphore> render_semaphores{};
    for (size_t i = 0; i < images.size(); ++i) {
        render_semaphores.emplace_back(device.createSemaphore(semaphore_info));
    }
    std::array<vk::Semaphore, MAX_FRAMES> acquire_semaphores{};
    for (uint64_t i = 0; i < MAX_FRAMES; ++i) {
        acquire_semaphores[i] = device.createSemaphore(semaphore_info);
    }

    return {swapchain,
            swapchain_format,
            surface_format,
            images,
            image_views,
            render_semaphores,
            acquire_semaphores,
            effect::api::vulkan::as_vulkan(desc.extent),
            static_cast<vk::PresentModeKHR>(present_mode),
            device,
            queue};
}
