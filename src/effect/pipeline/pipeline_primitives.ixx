module;

export module EffectRenderer.effect.pipeline_primitives;

export namespace effect {

enum PrimitiveTopology {
    TriangleList,
};

enum BlendMode {
    None,
    Additive,
    Alpha,
};

enum PolygonMode {
    Fill,
    Line,
    Point,
};

} // namespace effect
