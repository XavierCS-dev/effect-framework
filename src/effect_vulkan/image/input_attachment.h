#ifndef EFFECT_VULKAN_INPUT_ATTACHMENT_H
#define EFFECT_VULKAN_INPUT_ATTACHMENT_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/image/colour_attachment.h"
#include "effect_vulkan/image/image.h"
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {
class InputAttachment {
  public:
    GETTER_PRIVATE(descriptor_set)

    InputAttachment(Image image, vk::DescriptorSet descriptor_set)
        : m_image(image), m_descriptor_set{descriptor_set} {}

    RenderingAttachment as_colour_attachment();

  private:
    Image m_image;
    vk::DescriptorSet m_descriptor_set;
};
} // namespace effect::api::vulkan

#endif
