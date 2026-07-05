#include "effect_game/2d/collisions/collision_rect.hpp"
#include <print>

using namespace effect::game::D2;

CollisionRect CollisionRect::build(const CollisionRectDesc& desc) {
    std::println("{}", desc.width);
    std::println("{}", desc.height);
    float target_width = (desc.width / 2.0) * desc.xscale;
    float target_height = (desc.height / 2.0) * desc.yscale;
    float target_xorigin = desc.xorigin + desc.xoffset;
    float target_yorigin = desc.yorigin + desc.yoffset;
    return CollisionRect{.ytop = target_yorigin + target_height,
                         .ybottom = target_yorigin - target_height,
                         .xleft = target_xorigin - target_width,
                         .xright = target_xorigin + target_width};
}
