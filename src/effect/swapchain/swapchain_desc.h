#ifndef EFFECT_EFFECT_SWAPCHAIN_DESC_H
#define EFFECT_EFFECT_SWAPCHAIN_DESC_H

#include "effect/descriptors/descriptors.h"
#include "effect/util/util_macros.h"

namespace effect {

struct SwapchainDesc {
    SETTER(Extent2D, window_extent, extent)
    SETTER(Extent2D, draw_extent, extent)
    SETTER(Format, format, format)
    SETTER(PresentMode, present_mode, present_mode)

    Extent2D window_extent;
    Extent2D draw_extent;
    Format format;
    PresentMode present_mode;
};

} // namespace effect

#endif
