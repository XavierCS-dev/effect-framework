#pragma once

namespace effect::game::D2 {

struct CollisionRectDesc {
    float xorigin;
    float yorigin;
    float width;
    float height;
    float yscale;
    float xscale;
    float xoffset;
    float yoffset;
};

/// Axis aligned collision rec
struct CollisionRect {
    float ytop;
    float ybottom;
    float xleft;
    float xright;

    static CollisionRect build(const CollisionRectDesc& desc);
    static bool intersects(const CollisionRect& first,
                           const CollisionRect& second);
};
} // namespace effect::game::D2
