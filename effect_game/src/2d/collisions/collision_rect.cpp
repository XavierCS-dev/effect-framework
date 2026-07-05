#include "effect_game/2d/collisions/collision_rect.hpp"
#include <print>

using namespace effect::game::D2;

bool CollisionRect::intersects(const CollisionRect& first,
                               const CollisionRect& second) {
    return !(first.xright < second.xleft || first.xleft > second.xright ||
             first.ybottom > second.ytop || first.ytop < second.ybottom);
}

void CollisionRect::transform(CollisionRect& rect, const glm::vec2& transform) {
    rect.xleft += transform.x;
    rect.xright += transform.x;
    rect.ytop += transform.y;
    rect.ybottom += transform.y;
}
