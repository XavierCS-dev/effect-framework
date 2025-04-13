#ifndef EFFECT_RENDERER_DESCRIPTORS_H
#define EFFECT_RENDERER_DESCRIPTORS_H

namespace effect {

enum BlendMode {
    NONE,
    ALPHA,
    ADDITIVE,
};

enum PresentMode {
    VSYNC,
    UNLOCKED,
};

} // namespace effect

#endif
