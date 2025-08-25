#ifndef EFFECT_EFFECT_RENDERPASS_DESCRIPTORS_H
#define EFFECT_EFFECT_RENDERPASS_DESCRIPTORS_H

#include "effect/descriptors/descriptors.h"
#include "effect/primitives/dimensions.h"
#include "effect/util/util_macros.h"
#include <cstdint>
#include <vector>
namespace effect {

struct RenderPassDesc {
    SETTER(Rect2D, render_area, area)
    Rect2D render_area;
};

} // namespace effect

#endif
