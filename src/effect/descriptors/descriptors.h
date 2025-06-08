#ifndef EFFECT_EFFECT_DESCRIPTORS_H
#define EFFECT_EFFECT_DESCRIPTORS_H

#include <cstdint>
namespace effect {

enum Format {
    R16G16B16A16SFLOAT,
    R8G8B8A8SRGB,
    B8G8R8A8SRGB,
    D32SFLOAT,
};

enum PresentMode {
    UNLOCKED,
    VSYNC,
};

enum GraphicsAPI {
    WEBGPU,
    VULKAN,
};

struct Extent2D {
    uint32_t x;
    uint32_t y;
};

enum ColourSpace {
    SRGB,
    HDR,
    DEPTH,
};

enum GPUQueueType {
    GRAPHICS,
    COMPUTE,
};

} // namespace effect

#endif
