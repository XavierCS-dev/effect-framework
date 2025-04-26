module;

export module EffectRenderer.effect.descriptors;

export namespace effect {

enum Format {
    R16G16B16A16Sfloat,
    R8G8B8A8Srgb,
    D32Sfloat,
};

enum PresentMode {
    Unlocked,
    Vsync,
};

} // namespace effect
