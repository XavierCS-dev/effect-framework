#ifndef EFFECT_VULKAN_RENDER_ATTACHMENT_H
#define EFFECT_VULKAN_RENDER_ATTACHMENT_H

#include "effect/descriptors/descriptors.h"
#include "effect_vulkan/image/image.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class RenderAttachment {
  public:
    GETTER(image)
    GETTER(render_semaphore)
    GETTER(acquire_semaphore)
    GETTER(set)
    GETTER(load_op)
    GETTER(store_op)
    GETTER(clear_colour)
    GETTER(usages)

    RenderAttachment(Image image, vk::DescriptorSet set,
                     effect::AttachmentLoadOps load_op,
                     effect::AttachmentStoreOps store_op, Colour clear_colour,
                     RenderAttachmentUsages usages)
        : m_image{image}, m_set{set}, m_load_op{load_op}, m_store_op{store_op},
          m_clear_colour{clear_colour}, m_usages{usages} {}

    RenderAttachment(Image image, vk::Semaphore render_semaphore,
                     vk::Semaphore acquire_semaphore,
                     effect::AttachmentLoadOps load_op,
                     effect::AttachmentStoreOps store_op, Colour clear_colour,
                     RenderAttachmentUsages usages)
        : m_image{image}, m_render_semaphore{render_semaphore},
          m_acquire_semaphore{acquire_semaphore}, m_load_op{load_op},
          m_store_op{store_op}, m_clear_colour{clear_colour}, m_usages{usages} {
    }

    explicit operator vk::RenderingAttachmentInfo() const;

    void destroy();

  private:
    Image m_image;
    vk::Semaphore m_render_semaphore{nullptr};  // Optional
    vk::Semaphore m_acquire_semaphore{nullptr}; // Optional
    vk::DescriptorSet m_set{nullptr};           // Optional
    effect::AttachmentLoadOps m_load_op{effect::AttachmentLoadOps::Load};
    effect::AttachmentStoreOps m_store_op{effect::AttachmentStoreOps::Store};
    Colour m_clear_colour{};
    RenderAttachmentUsages m_usages{};
};

} // namespace effect::api::vulkan

#endif
