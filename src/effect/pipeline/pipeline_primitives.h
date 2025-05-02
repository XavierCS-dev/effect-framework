#ifndef EFFECT_EFFECT_PIPELINE_PRIMITIVES_H
#define EFFECT_EFFECT_PIPELINE_PRIMITIVES_H

namespace effect {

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

#endif
