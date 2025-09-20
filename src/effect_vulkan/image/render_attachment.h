#ifndef EFFECT_VULKAN_RENDER_ATTACHMENT_H
#define EFFECT_VULKAN_RENDER_ATTACHMENT_H

#include "effect/descriptors/descriptors.h"
#include "effect_vulkan/image/image.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

// NOT the swapchain image
// pipeline barriers should ensure the draw and transition of this is done
// before needing to do the swapchain image
class RenderAttachment {
  public:
    GETTER(image)
    GETTER(set)
    GETTER(load_op)
    GETTER(store_op)
    GETTER(clear_colour)

    RenderAttachment(Image image, vk::DescriptorSet set,
                     effect::AttachmentLoadOps load_op,
                     effect::AttachmentStoreOps store_op, Colour clear_colour)
        : m_image{image}, m_set{set}, m_load_op{load_op}, m_store_op{store_op},
          m_clear_colour{clear_colour} {}

    vk::RenderingAttachmentInfo vulkan_info();

    void destroy();

  private:
    Image m_image;
    vk::DescriptorSet m_set{nullptr};
    effect::AttachmentLoadOps m_load_op{effect::AttachmentLoadOps::Load};
    effect::AttachmentStoreOps m_store_op{effect::AttachmentStoreOps::Store};
    Colour m_clear_colour{};
};

} // namespace effect::api::vulkan

#endif
