#include "effect_renderer/common.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "vulkan/vulkan.hpp"

using namespace effect::renderer::vulkan;

vk::PresentModeKHR
get_present_mode(const Device& device, vk::SurfaceKHR surface,
                 effect::renderer::PresentMode present_mode) {
    auto available_present_modes =
        device.physical_device().getSurfacePresentModesKHR(surface);
    switch (present_mode) {
    case effect::renderer::PresentMode::eMailbox:
        for (auto& mode : available_present_modes) {
            if (mode == vk::PresentModeKHR::eMailbox) {
                return vk::PresentModeKHR::eMailbox;
            }
        }
        effect::log_err("Mailbox present mode not available, using FIFO",
                        std::source_location::current(), false);
        return vk::PresentModeKHR::eFifo;
    case effect::renderer::PresentMode::eFifo:
        for (auto& mode : available_present_modes) {
            if (mode == vk::PresentModeKHR::eFifoLatestReady) {
                return vk::PresentModeKHR::eFifoLatestReady;
            }
        }
        return vk::PresentModeKHR::eFifo;
    case effect::renderer::PresentMode::eUnlocked:
        return vk::PresentModeKHR::eImmediate;
    default:
        effect::log_err(std::format("Invalid present mode: {}",
                                    static_cast<uint32_t>(present_mode)),
                        std::source_location::current(), true);
    }

    // Dead code but compiler is upset without it..sometimes
    return vk::PresentModeKHR::eFifo;
}

Swapchain Swapchain::build(const SwapchainDesc& desc) {

    vk::PresentModeKHR vk_present_mode =
        get_present_mode(desc.device, desc.surface, desc.present_mode);

    auto surface_format =
        vk::SurfaceFormatKHR{desc.format, vk::ColorSpaceKHR::eSrgbNonlinear};
    auto swapchain_builder =
        vkb::SwapchainBuilder{desc.device.physical_device(),
                              desc.device.device(), desc.surface}
            .set_desired_format(surface_format)
            .set_desired_present_mode(
                static_cast<VkPresentModeKHR>(vk_present_mode))
            .set_desired_extent(desc.extent.width, desc.extent.height)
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
            desc.device.device().createSemaphore(semaphore_info));
    }
    std::array<vk::Semaphore, FRAMES_IN_FLIGHT> acquire_semaphores{};
    for (uint64_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        acquire_semaphores[i] =
            desc.device.device().createSemaphore(semaphore_info);
    }

    return {swapchain,
            static_cast<vk::Format>(vkb_swapchain.image_format),
            surface_format,
            desc.surface,
            images,
            image_views,
            render_semaphores,
            acquire_semaphores,
            desc.extent,
            vk_present_mode};
}
