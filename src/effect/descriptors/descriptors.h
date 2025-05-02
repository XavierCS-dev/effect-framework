#ifndef EFFECT_EFFECT_DESCRIPTORS_H
#define EFFECT_EFFECT_DESCRIPTORS_H

namespace effect {

enum Format {
    R16G16B16A16Sfloat,
    R8G8B8A8Srgb,
    D32Sfloat,
};

enum PresentMode {
    Unlocked,
    Vsync,
};

enum GraphicsAPI {
    WebGPU,
    Vulkan,
};

} // namespace effect

#endif
