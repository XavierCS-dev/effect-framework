#ifndef EFFECT_VULKAN_INPUT_ATTACHMENT_BUILDER_H
#define EFFECT_VULKAN_INPUT_ATTACHMENT_BUILDER_H

#include "effect/descriptors/input_attachment_descriptor.h"
#include "effect_vulkan/image/input_attachment.h"
namespace effect::api::vulkan {

struct InputAttachmentBuilder {
    InputAttachmentBuilder(Image image) : image{image} {}

    SETTER(Image, image, image)
    SETTER(vk::DescriptorSet, set, set)
    InputAttachmentDesc desc{};

    Image image;
    vk::DescriptorSet set{};
    InputAttachment build(vk::Device device);
};

} // namespace effect::api::vulkan

#endif
