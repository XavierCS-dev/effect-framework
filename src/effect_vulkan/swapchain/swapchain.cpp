#include "effect/descriptors/descriptors.h"
#include "effect/util/util.h"
#include "effect_vulkan/image/image.h"
#include "effect_vulkan/image/render_attachment.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include "effect_vulkan/util/util.h"
#include <cstdint>
#include <cstdlib>
#include <print>
#include <unistd.h>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

using namespace effect::api::vulkan;

void Swapchain::destroy(vk::Device device) {
    for (auto semaphore : m_render_semaphores) {
        device.destroySemaphore(semaphore);
    }

    for (auto semaphore : m_acquire_semaphores) {
        device.destroySemaphore(semaphore);
    }
    for (auto view : m_image_views) {
        device.destroyImageView(view);
    }
    device.destroySwapchainKHR(m_swapchain);
}

// Incrementing the current frame and performing modulo is the responsiblity of
// the renderer
void Swapchain::next_image(vk::Device device, Frame& frame,
                           uint64_t current_frame) {
    // Won't wait on the timeline semaphore here..not the responsibility of the
    // swapchain!

    auto next_img = device.acquireNextImageKHR(
        m_swapchain, UINT64_MAX, m_acquire_semaphores[current_frame]);
    if (next_img.result == vk::Result::eErrorOutOfDateKHR ||
        next_img.result == vk::Result::eSuboptimalKHR) {
        recreate_swapchain();
    } else {
        api::vulkan::check_result(next_img.result, "Swapchain::next_image",
                                  true);
    }

    m_current_image = next_img.value;

    frame.acquire_semaphore = m_acquire_semaphores[current_frame];
    frame.render_semaphore = m_render_semaphores[m_current_image];
    frame.swapchain_image_view = m_image_views[m_current_image];
}

void Swapchain::present(vk::Queue queue) {

    // Cannot transition the image here, as it must be in a cmd buffer which
    // needs to be submitted!

    auto present_info =
        vk::PresentInfoKHR{}
            .setWaitSemaphores(m_render_semaphores[m_current_image])
            .setSwapchains(m_swapchain)
            .setImageIndices(m_current_image);
    auto present_result = queue.presentKHR(&present_info);

    // Suboptimal khr handled in next image
    if (present_result != vk::Result::eSuboptimalKHR) {
        effect::api::vulkan::check_result(present_result,
                                          "Swapchain::next_image()", true);
    }
}
