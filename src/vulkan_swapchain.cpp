#include "vulkan_swapchain.h"
#include "VkBootstrap.h"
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

    auto draw_image_usages = vk::ImageUsageFlags{};
    draw_image_usages = vk::ImageUsageFlagBits::eTransferSrc |
                        vk::ImageUsageFlagBits::eTransferDst |
                        vk::ImageUsageFlagBits::eStorage |
                        vk::ImageUsageFlagBits::eColorAttachment;
    auto image_info =
        init::image_create_info(image_format, draw_extent, draw_image_usages);
    auto alloc_info = VmaAllocationCreateInfo{};
    alloc_info.usage = VMA_MEMORY_USAGE_GPU_ONLY;
    alloc_info.requiredFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
    auto draw_image = effect::Image{}
                          .set_format(vk::Format::eR16G16B16A16Sfloat)
                          .set_extent(draw_extent);
    vmaCreateImage(this->allocator,
                   reinterpret_cast<VkImageCreateInfo *>(&image_info),
                   &alloc_info, reinterpret_cast<VkImage *>(&draw_image.image),
                   &draw_image.allocation, nullptr);
    auto view_info = init::imageview_create_info(
        image_format, draw_image.image, vk::ImageAspectFlagBits::eColor);
    device.createImageView(&view_info, nullptr, &draw_image.image_view);

    return VulkanSwapchain{swapchain,   image_format, images,
                           image_views, extent,       draw_image};
}

} // namespace effect
