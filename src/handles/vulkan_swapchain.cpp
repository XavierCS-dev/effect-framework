#include "vulkan_swapchain.h"
#include "SDL3/SDL_video.h"
#include "VkBootstrap.h"
#include "vk_mem_alloc.h"
#include "vulkan_handles.h"
#include <cstdlib>
#include <print>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

Swapchain SwapchainBuilder::build(VulkanHandles& handles) {
    vkb::SwapchainBuilder swapchain_builder{handles.physical_device,
                                            handles.device, handles.surface};
    vk::Format image_format;

    vk::SurfaceFormatKHR surface_format;

    if (hdr) {
        std::println("HDR is not implemented");
        std::abort();
    } else {
        image_format = vk::Format::eB8G8R8A8Unorm;
        surface_format = vk::SurfaceFormatKHR{
            image_format, vk::ColorSpaceKHR::eSrgbNonlinear};
    }

    auto vkb_swapchain =
        swapchain_builder.set_desired_format(surface_format)
            .set_desired_present_mode(
                static_cast<VkPresentModeKHR>(this->present_mode))
            .set_desired_extent(this->window_dimensions.width,
                                this->window_dimensions.height)
            .add_image_usage_flags(VK_IMAGE_USAGE_TRANSFER_DST_BIT)
            .build()
            .value();
    auto extent = vkb_swapchain.extent;
    vk::Extent3D draw_extent;
    draw_extent = vk::Extent3D{extent.width, extent.height, 1};
    auto swapchain = vkb_swapchain.swapchain;
    auto images_o = vkb_swapchain.get_images().value();
    auto image_views_o = vkb_swapchain.get_image_views().value();

    auto convert_image = [](VkImage image) -> vk::Image {
        return static_cast<vk::Image>(image);
    };

    auto convert_image_view = [](VkImageView image_view) -> vk::ImageView {
        return static_cast<vk::ImageView>(image_view);
    };

    auto images = std::vector<vk::Image>{images_o.size()};
    auto image_views = std::vector<vk::ImageView>{image_views_o.size()};
    std::transform(images_o.begin(), images_o.end(), images.begin(),
                   convert_image);
    std::transform(image_views_o.begin(), image_views_o.end(),
                   image_views.begin(), convert_image_view);

    return Swapchain{.swapchain = swapchain,
                     .image_format = image_format,
                     .images = images,
                     .image_views = image_views,
                     .extent = extent};
}

void Swapchain::destroy(VulkanHandles& handles) {
    for (auto view : this->image_views) {
        handles.device.destroyImageView(view);
    }
    handles.device.destroySwapchainKHR(this->swapchain);
}

// Going to have to redo this..
void Swapchain::recreate_swapchain(const VulkanHandles& handles,
                                   SDL_Window* window, VmaAllocator allocator) {
    cleanup_swapchain(handles);
    vkb::SwapchainBuilder swapchain_builder{handles.physical_device,
                                            handles.device, handles.surface};
    auto image_format = vk::Format::eB8G8R8A8Unorm;
    auto surface_format =
        vk::SurfaceFormatKHR{image_format, vk::ColorSpaceKHR::eSrgbNonlinear};
    int width;
    int height;
    SDL_GetWindowSize(window, &width, &height);
    auto vkb_swapchain =
        swapchain_builder.set_desired_format(surface_format)
            .set_desired_present_mode(
                static_cast<VkPresentModeKHR>(this->present_mode))
            .set_desired_extent(width, height)
            .add_image_usage_flags(VK_IMAGE_USAGE_TRANSFER_DST_BIT)
            .build()
            .value();

    auto swapchain = vkb_swapchain.swapchain;
    auto images_o = vkb_swapchain.get_images().value();
    auto image_views_o = vkb_swapchain.get_image_views().value();

    auto convert_image = [](VkImage image) -> vk::Image {
        return static_cast<vk::Image>(image);
    };

    auto convert_image_view = [](VkImageView image_view) -> vk::ImageView {
        return static_cast<vk::ImageView>(image_view);
    };

    auto images = std::vector<vk::Image>{images_o.size()};
    auto image_views = std::vector<vk::ImageView>{image_views_o.size()};
    std::transform(images_o.begin(), images_o.end(), images.begin(),
                   convert_image);
    std::transform(image_views_o.begin(), image_views_o.end(),
                   image_views.begin(), convert_image_view);
    this->images = images;
    this->image_views = image_views;
    this->swapchain = swapchain;
}

void Swapchain::cleanup_swapchain(const VulkanHandles& handles) {
    handles.device.destroySwapchainKHR(swapchain);

    for (auto image_view : image_views) {
        handles.device.destroyImageView(image_view);
    }
}
