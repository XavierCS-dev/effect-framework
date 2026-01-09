#ifndef EFFECT_VULKAN_RENDER_INSTANCE_H
#define EFFECT_VULKAN_RENDER_INSTANCE_H

#include "effect_vulkan/buffers/buffer_allocator.h"
#include <effect_renderer/common.hpp>
#include <vulkan/vulkan.hpp>
namespace effect::api::vulkan {

struct RenderInstanceBlock {
    uint32_t first_instance;
    uint32_t count;
    renderer::MeshID mesh;
    MemoryBlock memory_info;
};

} // namespace effect::api::vulkan

#endif
