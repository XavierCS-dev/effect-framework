#ifndef EFFECT_RENDERER_RENDER_NODE_HPP
#define EFFECT_RENDERER_RENDER_NODE_HPP

#include <effect_renderer/common.hpp>
#include <effect_renderer/primitives/draw_cmd.hpp>
#include <vector>

namespace effect::renderer {
struct RenderNode {
    std::vector<DrawCmd> draws{};
    MeshID mesh;
    RenderInstanceBlockID instance_block;
};

} // namespace effect::renderer

#endif
