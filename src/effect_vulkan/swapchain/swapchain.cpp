#include "effect_vulkan/swapchain/swapchain.h"

using namespace effect::api::vulkan;

void Swapchain::destroy() {
    for (auto semaphore : m_acquire_semaphores) {
        m_device.destroySemaphore(semaphore);
    }
    m_device.destroyFence(m_render_fence);
    for (auto view : m_image_views) {
        m_device.destroyImageView(view);
    }
    m_device.destroySwapchainKHR(m_swapchain);
}
