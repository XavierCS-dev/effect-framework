#ifndef EFFECT_VULKAN_SWAPCHAIN_ATTACHMENT_H
#define EFFECT_VULKAN_SWAPCHAIN_ATTACHMENT_H

#include "effect/descriptors/descriptors.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/image/image.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class SwapchainAttachment {
  public:
    GETTER_PRIVATE(image)
    GETTER_PRIVATE(render_semaphore)
    GETTER_PRIVATE(acquire_semaphore)
    GETTER_PRIVATE(load_op)
    GETTER_PRIVATE(store_op)
    GETTER_PRIVATE(clear_colour)

    vk::MemoryBarrier2 transition_to_drawable();
    vk::RenderingAttachmentInfo info();

  private:
    Image m_image;
    vk::Semaphore m_render_semaphore{};
    vk::Semaphore m_acquire_semaphore{};
    effect::AttachmentLoadOps m_load_op{effect::AttachmentLoadOps::Load};
    effect::AttachmentStoreOps m_store_op{effect::AttachmentStoreOps::Store};
    Colour m_clear_colour{};
};

} // namespace effect::api::vulkan

#endif
