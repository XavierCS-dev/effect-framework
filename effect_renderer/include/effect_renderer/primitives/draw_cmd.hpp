#ifndef EFFECT_RENDERER_DRAW_CMD_HPP
#define EFFECT_RENDERER_DRAW_CMD_HPP

#include <cstdint>

namespace effect::renderer {

struct FragmentPushConstants {
    uint32_t texture_index;
    uint32_t sampler_index;
};

struct DrawCmd {
    uint32_t index_count;
    uint32_t instance_count;
    uint32_t first_index;
    uint32_t vertex_offset;
    uint32_t first_instance;
    // Temp until draw indirect
    FragmentPushConstants texturing_ids{};
};

} // namespace effect::renderer

#endif
