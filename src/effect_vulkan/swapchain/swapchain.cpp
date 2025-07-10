#include "effect_vulkan/swapchain/swapchain.h"
#include "effect/descriptors/descriptors.h"
#include "effect/util/util.h"
#include "effect_vulkan/image/colour_attachment.h"
#include "effect_vulkan/image/image.h"
#include "effect_vulkan/swapchain/render_attachment.h"
#include "effect_vulkan/util/util.h"
#include <cstdlib>
#include <print>
#include <unistd.h>
#include <vulkan/vulkan_enums.hpp>

using namespace effect::api::vulkan;

void Swapchain::destroy() {
    for (auto semaphore : m_render_semaphores) {
        m_device.destroySemaphore(semaphore);
    }

    for (auto semaphore : m_acquire_semaphores) {
        m_device.destroySemaphore(semaphore);
    }
    for (auto view : m_image_views) {
        m_device.destroyImageView(view);
    }
    m_device.destroySwapchainKHR(m_swapchain);
}

RenderingAttachment Swapchain::next_image() {
    m_queue.waitIdle();

    auto current_frame = m_frame % MAX_FRAMES;
    auto next_img_res = m_device.acquireNextImageKHR(
        m_swapchain, 999999999, m_acquire_semaphores[current_frame], nullptr);

    effect::api::vulkan::check_result(next_img_res.result,
                                      "Swapchain::next_image()", true);
    auto next_img = next_img_res.value;
    auto image_view = m_image_views[next_img];
    auto image = m_images[next_img];
    auto image_layout = vk::ImageLayout::eColorAttachmentOptimal;
    m_current_image = next_img;

    auto render_semaphore = m_render_semaphores[next_img];
    auto acquire_semaphore = m_acquire_semaphores[current_frame];
    return RenderingAttachment{}
        .set_view(image_view)
        .set_layout(image_layout)
        .set_load_op(effect::AttachmentLoadOps::Clear)
        .set_store_op(effect::AttachmentStoreOps::Store)
        .set_render_semaphore(render_semaphore)
        .set_acquire_semaphore(acquire_semaphore)
        .set_clear_colour(Colour{}.set_r(1.0).set_g(1.0).set_b(1.0).set_a(1.0))
        .set_usage(effect::RenderingAttachmentUsage::Present)
        .set_image(image);
}

void Swapchain::present() {

    // I think this may not be done, check it carefully
    auto present_info =
        vk::PresentInfoKHR{}
            .setWaitSemaphores(m_render_semaphores[m_current_image])
            .setSwapchains(m_swapchain)
            .setImageIndices(m_current_image);
    auto present_result = m_queue.presentKHR(&present_info);
    effect::api::vulkan::check_result(present_result, "Swapchain::next_image()",
                                      false);
    ++m_frame;
}
