#ifndef EFFECT_EFFECT_RENDER_NODE_H
#define EFFECT_EFFECT_RENDER_NODE_H

#include "effect/common.h"
#include "effect/primitives/draw_cmd.h"
#include <vector>
namespace effect {
struct RenderNode {
    std::vector<DrawCmd> draws{};
    MeshID mesh;
    RenderInstanceBlockID instance_block;
};

} // namespace effect

#endif
