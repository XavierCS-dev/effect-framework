#ifndef EFFECT_GAME_COLLISION_RECT_HPP
#define EFFECT_GAME_COLLISION_RECT_HPP

#include "glm/ext/vector_float2.hpp"
namespace effect::game::D2 {

struct CollisionRectDesc {
    float xorigin;
    float yorigin;
    float width;
    float height;
    float xscale;
    float yscale;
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
    static void transform(CollisionRect& rect, const glm::vec2& transform);
};
} // namespace effect::game::D2

#endif
