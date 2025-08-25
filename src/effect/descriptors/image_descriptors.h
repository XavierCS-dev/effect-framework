#ifndef EFFECT_EFFECT_IMAGE_DESCRIPTORS_H
#define EFFECT_EFFECT_IMAGE_DESCRIPTORS_H

#include "effect/descriptors/descriptors.h"
#include "effect/primitives/dimensions.h"
#include "effect/util/util_macros.h"
namespace effect {

struct ImageDesc {
    SETTER(ImageUsage, usage, usage)
    SETTER(Format, format, format)
    SETTER(Extent3D, extent, extent)

    ImageUsage usage{};
    Format format{};
    Extent3D extent{};
};
} // namespace effect

#endif
