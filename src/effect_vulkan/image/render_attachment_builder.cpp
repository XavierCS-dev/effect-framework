#include "effect_vulkan/image/image.h"
#include "effect_vulkan/image/image_builder.h"
#include "effect_vulkan/image/render_attachment.h"
#include "effect_vulkan/image/render_attachment_builder.h"

using namespace effect::api::vulkan;

RenderAttachment RenderAttachmentBuilder::build(vk::Device device,
                                                VmaAllocator allocator) {
    auto image =
        ImageBuilder{}.set_desc(desc.image_desc).build(device, allocator);
    auto descriptor_image_info = vk::DescriptorImageInfo{}
                                     .setImageView(image.view())
                                     .setImageLayout(image.layout());
    auto descriptor_write =
        vk::WriteDescriptorSet{}
            .setDstSet(set)
            .setDstBinding(0)
            .setDstArrayElement(0)
            .setDescriptorType(vk::DescriptorType::eInputAttachment)
            .setImageInfo(descriptor_image_info);
    device.updateDescriptorSets(descriptor_write, nullptr);
    return RenderAttachment{
        image,      set, desc.load_op, desc.store_op, desc.clear_colour,
        desc.usages};
}
