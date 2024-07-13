#include "vulkan_swapchain.h"
#include "VkBootstrap.h"
#include "physical_size.h"
#include <cstdlib>
#include <print>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_handles.hpp>

namespace effect {

VulkanSwapchainBuilder &
VulkanSwapchainBuilder::set_handles(vk::Device device,
                                    vk::PhysicalDevice physical_device,
                                    vk::SurfaceKHR surface) {
    this->device = device;
    this->physical_device = physical_device;
    this->surface = surface;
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

VulkanSwapchain VulkanSwapchainBuilder::build() {
    if (this->physical_device == nullptr || this->device == nullptr ||
        this->surface == nullptr) {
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

    return VulkanSwapchain{swapchain, image_format, images, image_views,
                           extent};
}

} // namespace effect
