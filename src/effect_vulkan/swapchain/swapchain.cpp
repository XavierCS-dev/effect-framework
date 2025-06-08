#include "effect_vulkan/swapchain/swapchain.h"

using namespace effect::api::vulkan;

void Swapchain::destroy() {
    m_device.destroySemaphore(m_acquire_semaphore);
    m_device.destroySemaphore(m_render_semaphore);
    m_device.destroyFence(m_present_fence);
    for (auto view : m_image_views) {
        m_device.destroyImageView(view);
    }
    m_device.destroySwapchainKHR(m_swapchain);
}
