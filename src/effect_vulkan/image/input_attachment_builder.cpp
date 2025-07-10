#include "effect_vulkan/image/input_attachment_builder.h"
#include "effect_vulkan/image/input_attachment.h"
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

InputAttachment InputAttachmentBuilder::build(vk::Device device) {
    auto image_info = vk::DescriptorImageInfo{}
                          .setImageView(image.view())
                          .setImageLayout(image.layout());
    auto descriptor_write =
        vk::WriteDescriptorSet{}
            .setDstSet(set)
            .setDstBinding(0)
            .setDstArrayElement(0)
            .setDescriptorType(vk::DescriptorType::eInputAttachment)
            .setImageInfo(image_info);
    device.updateDescriptorSets(descriptor_write, nullptr);
    return InputAttachment{image, set};
};
