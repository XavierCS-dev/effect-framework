#ifndef EFFECT_EFFECT_DESCRIPTORS_H
#define EFFECT_EFFECT_DESCRIPTORS_H

#include "effect/util/util_macros.h"
#include <cmath>
#include <cstdint>
namespace effect {

enum class Format {
    R16G16B16A16SFLOAT,
    R8G8B8A8SRGB,
    B8G8R8A8SRGB,
    D32SFLOAT,
};

enum class PresentMode {
    UNLOCKED,
    VSYNC,
};

enum class GraphicsAPI {
    WEBGPU,
    VULKAN,
};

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

enum class ColourSpace {
    SRGB,
    HDR,
    DEPTH,
};

enum class GPUQueueType {
    GRAPHICS,
    COMPUTE,
};

struct Colour {
    SETTER(float_t, r, r);
    SETTER(float_t, g, g);
    SETTER(float_t, b, b);
    SETTER(float_t, a, a);
    float_t r{};
    float_t g{};
    float_t b{};
    float_t a{};
};

enum class AttachmentLoadOps {
    LOAD,
    CLEAR,
};

enum class AttachmentStoreOps {
    STORE,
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

enum class ImageUsage { TEXTURE, DRAW_IMAGE, DEPTH };

} // namespace effect

#endif
