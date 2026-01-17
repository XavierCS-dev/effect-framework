#ifndef EFFECT_VULKAN_RENDER_INSTANCE_H
#define EFFECT_VULKAN_RENDER_INSTANCE_H

#include "effect_vulkan/buffers/buffer_allocator.h"
#include <effect_renderer/common.h>
#include <vulkan/vulkan.hpp>
namespace effect::api::vulkan {

struct RenderInstanceBlock {
    uint32_t first_instance;
    uint32_t count;
    EfeMeshID mesh;
    MemoryBlock memory_info;
};

} // namespace effect::api::vulkan

#endif
