#ifndef EFFECT_EFFECT_DIMENSIONS_H
#define EFFECT_EFFECT_DIMENSIONS_H

#include "effect/util/util_macros.h"
#include <cstdint>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {
struct Extent2D {
    SETTER(uint32_t, width, width)
    SETTER(uint32_t, height, height)
    uint32_t width{};
    uint32_t height{};
};

struct Extent3D {
    SETTER(uint32_t, width, width)
    SETTER(uint32_t, height, height)
    SETTER(uint32_t, depth, depth)
    uint32_t width{};
    uint32_t height{};
    uint32_t depth{};
};

struct Offset2D {
    SETTER(int32_t, x, x)
    SETTER(int32_t, y, y)
    int32_t x{};
    int32_t y{};
};

struct Rect2D {
    SETTER(Offset2D, offset, offset)
    SETTER(Extent2D, extent, extent)
    Offset2D offset{};
    Extent2D extent{};
};

} // namespace effect

#endif
