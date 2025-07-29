#ifndef EFFECT_VULKAN_RENDER_ATTACHMENT_BUILDER_H
#define EFFECT_VULKAN_RENDER_ATTACHMENT_BUILDER_H

#include "effect/descriptors/render_attachment_descriptors.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/image/render_attachment.h"
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {

// This is used by the device implementation, the swapchain implementation will
// create an image via a new image descriptor then put the render attachment
// together itself
class RenderAttachmentBuilder {
  public:
    SETTER(RenderAttachmentDesc, desc, desc)
    SETTER(vk::DescriptorSet, set, set)

    RenderAttachmentDesc desc{};
    vk::DescriptorSet set{};

    RenderAttachment build(vk::Device device, VmaAllocator allocator);

  private:
};

} // namespace effect::api::vulkan

#endif
