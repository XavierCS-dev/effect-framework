#ifndef EFFECT_EFFECT_RENDER_ATTACHMENT_DESCRIPTORS_H
#define EFFECT_EFFECT_RENDER_ATTACHMENT_DESCRIPTORS_H

#include "effect/descriptors/descriptors.h"
#include "effect/descriptors/image_descriptors.h"
#include "effect/util/util_macros.h"
namespace effect {

struct RenderAttachmentDescriptor {
    SETTER(ImageDesc, image_desc, desc)
    SETTER(effect::AttachmentLoadOps, load_op, op)
    SETTER(effect::AttachmentStoreOps, store_op, op)
    SETTER(RenderAttachmentUsages, usage, usages)
    SETTER(Colour, clear_colour, colour)

    ImageDesc image_desc{};
    effect::AttachmentLoadOps load_op{};
    effect::AttachmentStoreOps store_op{};
    RenderAttachmentUsages usages{};
    Colour clear_colour{};
};

} // namespace effect

#endif
