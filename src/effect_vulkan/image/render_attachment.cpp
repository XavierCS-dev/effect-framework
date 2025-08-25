#include "effect_vulkan/image/render_attachment.h"
#include "effect_vulkan/util/util.h"
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void RenderAttachment::destroy() { m_image.destroy(); }

vk::RenderingAttachmentInfo RenderAttachment::vulkan_info() {
    return vk::RenderingAttachmentInfo{}
        .setImageView(m_image.view())
        .setImageLayout(m_image.layout())
        .setLoadOp(api::vulkan::as_vulkan(
            m_load_op)) // Need their own implicit conversion methods
        .setStoreOp(api::vulkan::as_vulkan(m_store_op))
        .setClearValue(api::vulkan::as_vulkan(m_clear_colour));
}
