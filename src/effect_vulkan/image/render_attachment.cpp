#include "effect_vulkan/image/render_attachment.h"
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void RenderAttachment::destroy() { m_image.destroy(); }

RenderAttachment::operator vk::RenderingAttachmentInfo() const {
    return vk::RenderingAttachmentInfo{}
        .setImageView(m_image.view())
        .setImageLayout(m_image.layout())
        .setLoadOp(m_load_op) // Need their own implicit conversion methods
        .setStoreOp(m_store_op)
        .setClearValue(m_clear_colour);
}
