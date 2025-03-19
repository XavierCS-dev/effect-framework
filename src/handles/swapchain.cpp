#include "swapchain.h"
#include <print>

using namespace effect;

void Swapchain::destroy(VulkanHandles& handles) {
    for (auto semaphore : this->m_semaphores) {
        handles.device.destroySemaphore(semaphore);
    }
    for (auto view : this->m_image_views) {
        handles.device.destroyImageView(view);
    }
    handles.device.destroySwapchainKHR(this->m_swapchain);
}

// Going to have to redo this..
void Swapchain::recreate_swapchain(VulkanHandles& handles, SDL_Window* window,
                                   VmaAllocator allocator) {
    this->destroy(handles);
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
                static_cast<VkPresentModeKHR>(this->m_present_mode))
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
    this->m_images = images;
    this->m_image_views = image_views;
    this->m_swapchain = swapchain;
}

vk::Image next_image(VulkanHandles& handles, uint64_t frame) {
    ///
    std::println("Swapchain::next_image(): Unimplemented");
    abort();
}
