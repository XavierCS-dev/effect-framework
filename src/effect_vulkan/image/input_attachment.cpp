#include "effect_vulkan/image/input_attachment.h"
#include "effect/descriptors/descriptors.h"
#include "effect_vulkan/image/colour_attachment.h"

using namespace effect::api::vulkan;

RenderingAttachment InputAttachment::as_colour_attachment() {
    return RenderingAttachment{}
        .set_view(m_image.view())
        .set_layout(m_image.layout())
        .set_image(m_image.image())
        .set_load_op(effect::AttachmentLoadOps::Clear)
        .set_store_op(effect::AttachmentStoreOps::Store)
        .set_clear_colour(Colour{1, 1, 1, 1});
};
