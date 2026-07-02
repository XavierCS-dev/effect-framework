#include "effect_game/2d/collisions/collision_rect.hpp"

using namespace effect::game::D2;

bool CollisionRect::intersects(const CollisionRect& first,
                               const CollisionRect& second) {
    return !(first.xright > second.xleft || first.xleft < second.xright ||
             first.ybottom > second.ytop || first.ytop < second.ybottom);
}
