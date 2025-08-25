#ifndef EFFECT_EFFECT_SWAPCHAIN_DESCRIPTORS_H
#define EFFECT_EFFECT_SWAPCHAIN_DESCRIPTORS_H

#include "effect/descriptors/descriptors.h"
#include "effect/primitives/dimensions.h"
#include "effect/util/util_macros.h"

namespace effect {

struct SwapchainDesc {
    SETTER(Extent2D, extent, extent)
    SETTER(Format, swapchain_format, format)
    SETTER(PresentMode, present_mode, present_mode)

    Extent2D extent;
    Format swapchain_format;
    PresentMode present_mode;
};

} // namespace effect

#endif
