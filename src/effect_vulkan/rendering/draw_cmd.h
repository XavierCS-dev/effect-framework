#ifndef EFFECT_VULKAN_DRAW_CMD_H
#define EFFECT_VULKAN_DRAW_CMD_H

#include "effect_vulkan/pipeline/push_constants.h"
#include <array>
#include <cstdint>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

// Think of this as an entity or instance to be drawn
// This is rebuilt every frame
// For now these render objects will be drawn one at a time
// after the frame graph is working, they will be done in one draw call,
// and thus the contents here will need to change
struct DrawCmd {
    uint32_t index_count;
    uint32_t instance_count;
    uint32_t first_index;
    uint32_t vertex_offset;
    uint32_t first_instance;
    // Temp until draw indirect
    FragmentPushConstants texturing_ids{};
};

} // namespace effect::api::vulkan

#endif
