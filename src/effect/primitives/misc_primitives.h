#ifndef EFFECT_EFFECT_MISC_PRIMITIVES_H
#define EFFECT_EFFECT_MISC_PRIMITIVES_H

#include <cstdint>
namespace effect {

struct Extent2D {
    uint32_t x{};
    uint32_t y{};
};

struct Extent3D {
    uint32_t x{};
    uint32_t y{};
    uint32_t z{};
};

} // namespace effect

#endif
