#include "swapchain.h"
#include "command_pool.h"
#include "effect_debug.h"
#include "util.h"
#include "vulkan_handles.h"
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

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
void Swapchain::recreate_swapchain(VulkanHandles& handles, SDL_Window* window) {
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

uint32_t Swapchain::next_image(VulkanHandles& handles, CommandPool& pool,
                               uint32_t frame) {
    auto next_semaphore = this->m_semaphores[frame % this->m_semaphores.size()];
    std::array<vk::SemaphoreSubmitInfo, 1> semaphore_info = {
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(next_semaphore)
            .setDeviceIndex(0)
            .setStageMask(vk::PipelineStageFlagBits2::eTopOfPipe)};
    auto image_index = handles.device.acquireNextImageKHR(
        this->m_swapchain, 1000000000, next_semaphore);
    util::check_error(image_index.result, "Swapchain::next_image()");
    pool.record(
        [&](vk::CommandBuffer cmd) {
            auto image_barrier =
                vk::ImageMemoryBarrier2{}
                    .setImage(this->m_images[image_index.value])
                    .setSrcQueueFamilyIndex(handles.graphics_queue.queue_family)
                    .setDstQueueFamilyIndex(handles.graphics_queue.queue_family)
                    .setSrcAccessMask(vk::AccessFlagBits2::eNone)
                    .setSrcStageMask(vk::PipelineStageFlagBits2::eNone)
                    .setDstAccessMask(vk::AccessFlagBits2::eMemoryWrite |
                                      vk::AccessFlagBits2::eMemoryRead)
                    .setDstStageMask(vk::PipelineStageFlagBits2::eBottomOfPipe)
                    .setOldLayout(vk::ImageLayout::eUndefined)
                    .setNewLayout(vk::ImageLayout::ePresentSrcKHR)
                    .setSubresourceRange(
                        vk::ImageSubresourceRange{}
                            .setBaseArrayLayer(0)
                            .setBaseMipLevel(0)
                            .setLayerCount(vk::RemainingArrayLayers)
                            .setLevelCount(vk::RemainingMipLevels)
                            .setAspectMask(vk::ImageAspectFlagBits::eColor));
            auto dependency_info =
                vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier);
            cmd.pipelineBarrier2(dependency_info);
            return EffectError::Success;
        },
        handles, semaphore_info);
    return image_index.value;
}

void Swapchain::present(VulkanHandles& handles,
                        std::span<vk::Semaphore> wait_semaphores,
                        uint32_t image_index) {
    vk::Result result{};
    auto present_info = vk::PresentInfoKHR{}
                            .setWaitSemaphores(wait_semaphores)
                            .setSwapchains(this->m_swapchain)
                            .setImageIndices(image_index)
                            .setResults(result);
    auto pres_result = handles.graphics_queue.queue.presentKHR(present_info);
    util::check_error(pres_result, "Swapchain::present()");
    util::check_error(result, "Swapchain::present()");
}

void Swapchain::to_transfer_dst(VulkanHandles& handles, CommandPool& pool,
                                uint32_t image) {
#ifndef NDEBUG
    if (image >= this->m_images.size()) {
        std::println("Received image index {}, but only have {} images!", image,
                     this->m_images.size());
    }

    /// ADD EXTRA CHECK HERE AND BELOW FOR IMAGE TRANSITION STATES ETC
#endif
    pool.record(
        [&](vk::CommandBuffer cmd) {
            auto image_barrier =
                vk::ImageMemoryBarrier2{}
                    .setSrcStageMask(vk::PipelineStageFlagBits2::eBottomOfPipe)
                    .setSrcAccessMask(vk::AccessFlagBits2::eNone)
                    .setDstStageMask(vk::PipelineStageFlagBits2::eTransfer)
                    .setDstAccessMask(vk::AccessFlagBits2::eTransferWrite)
                    .setImage(this->m_images[image])
                    .setOldLayout(vk::ImageLayout::eUndefined)
                    .setNewLayout(vk::ImageLayout::eTransferDstOptimal)
                    .setSubresourceRange(
                        vk::ImageSubresourceRange{}
                            .setBaseArrayLayer(0)
                            .setBaseMipLevel(0)
                            .setLayerCount(vk::RemainingArrayLayers)
                            .setLevelCount(vk::RemainingMipLevels)
                            .setAspectMask(vk::ImageAspectFlagBits::eColor));
            auto dependency_info = vk::DependencyInfo{}
                                       .setImageMemoryBarrierCount(1)
                                       .setImageMemoryBarriers(image_barrier);
            cmd.pipelineBarrier2(dependency_info);
            return EffectError::Success;
        },
        handles);
}

void Swapchain::to_present(VulkanHandles& handles, CommandPool& pool,
                           uint32_t image) {
#ifndef NDEBUG
    if (image >= this->m_images.size()) {
        std::println("Received image index {}, but only have {} images!", image,
                     this->m_images.size());
    }
#endif
    pool.record(
        [&](vk::CommandBuffer cmd) {
            auto image_barrier =
                vk::ImageMemoryBarrier2{}
                    .setSrcStageMask(vk::PipelineStageFlagBits2::eTransfer)
                    .setSrcAccessMask(vk::AccessFlagBits2::eTransferWrite)
                    .setDstStageMask(vk::PipelineStageFlagBits2::eBottomOfPipe)
                    .setDstAccessMask(vk::AccessFlagBits2::eNone)
                    .setImage(this->m_images[image])
                    .setOldLayout(vk::ImageLayout::eTransferDstOptimal)
                    .setNewLayout(vk::ImageLayout::ePresentSrcKHR)
                    .setSubresourceRange(
                        vk::ImageSubresourceRange{}
                            .setBaseArrayLayer(0)
                            .setBaseMipLevel(0)
                            .setLayerCount(vk::RemainingArrayLayers)
                            .setLevelCount(vk::RemainingMipLevels)
                            .setAspectMask(vk::ImageAspectFlagBits::eColor));
            auto dependency_info = vk::DependencyInfo{}
                                       .setImageMemoryBarrierCount(1)
                                       .setImageMemoryBarriers(image_barrier);
            cmd.pipelineBarrier2(dependency_info);
            return EffectError::Success;
        },
        handles);
}
