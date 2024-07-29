#include "vulkan_swapchain.h"
#include "SDL3/SDL_video.h"
#include "VkBootstrap.h"
#include "images.h"
#include "physical_size.h"
#include "vk_init.h"
#include "vk_mem_alloc.h"
#include <cstdlib>
#include <print>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

VulkanSwapchainBuilder &VulkanSwapchainBuilder::set_handles(
    vk::Device device, vk::PhysicalDevice physical_device,
    vk::SurfaceKHR surface, VmaAllocator allocator) {
    this->device = device;
    this->physical_device = physical_device;
    this->surface = surface;
    this->allocator = allocator;
    return *this;
}

VulkanSwapchainBuilder &
VulkanSwapchainBuilder::set_present_mode(vk::PresentModeKHR present_mode) {
    this->present_mode = present_mode;
    return *this;
}

VulkanSwapchainBuilder &
VulkanSwapchainBuilder::set_window_dimensions(PhysicalSize window_dimensions) {
    this->window_dimensions = window_dimensions;
    return *this;
}

VulkanSwapchainBuilder &
VulkanSwapchainBuilder::set_draw_dimensions(PhysicalSize draw_dimensions) {
    this->draw_dimensions = draw_dimensions;
    return *this;
}

VulkanSwapchainBuilder &
VulkanSwapchainBuilder::set_sync_draw_extent_to_window(bool sync) {
    this->sync_draw_extent_to_window = sync;
    return *this;
}

VulkanSwapchain VulkanSwapchainBuilder::build() {
    if (this->physical_device == nullptr || this->device == nullptr ||
        this->surface == nullptr || this->allocator == nullptr) {
        std::println("Error (VulkanSwapchainBuilder::build): Vulkan handles "
                     "uninitialised");
        std::abort();
    }
    vkb::SwapchainBuilder swapchain_builder{this->physical_device, this->device,
                                            this->surface};
    auto image_format = vk::Format::eB8G8R8A8Unorm;
    auto surface_format =
        vk::SurfaceFormatKHR{image_format, vk::ColorSpaceKHR::eSrgbNonlinear};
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
    if (sync_draw_extent_to_window) {
        draw_extent = vk::Extent3D{}
                          .setWidth(extent.width)
                          .setHeight(extent.height)
                          .setDepth(1);
    } else {
        draw_extent = vk::Extent3D{}
                          .setWidth(draw_dimensions.width)
                          .setHeight(draw_dimensions.height)
                          .setDepth(1);
    }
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

    auto draw_image = ImageBuilder{}
                          .set_extent(draw_extent)
                          .set_handles(allocator, device)
                          .build();

    return VulkanSwapchain{.swapchain = swapchain,
                           .image_format = image_format,
                           .images = images,
                           .image_views = image_views,
                           .extent = extent,
                           .draw_image = draw_image};
}

void VulkanSwapchain::recreate_swapchain(const VulkanHandles &handles,
                                         SDL_Window *window,
                                         VmaAllocator allocator,
                                         bool sync_draw_extent_to_window) {
    cleanup_swapchain(handles, allocator);
    vkb::SwapchainBuilder swapchain_builder{handles.physical_device,
                                            handles.device, handles.surface};
    auto image_format = vk::Format::eB8G8R8A8Unorm;
    auto surface_format =
        vk::SurfaceFormatKHR{image_format, vk::ColorSpaceKHR::eSrgbNonlinear};
    int width;
    int height;
    if (sync_draw_extent_to_window) {
        SDL_GetWindowSize(window, &width, &height);
    } else {
        width = this->extent.width;
        height = this->extent.height;
    }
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

void VulkanSwapchain::cleanup_swapchain(const VulkanHandles &handles,
                                        VmaAllocator allocator) {
    handles.device.destroySwapchainKHR(swapchain);

    for (auto image_view : image_views) {
        handles.device.destroyImageView(image_view);
    }
}

} // namespace effect
