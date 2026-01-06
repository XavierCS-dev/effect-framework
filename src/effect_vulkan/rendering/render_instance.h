#ifndef EFFECT_VULKAN_RENDER_INSTANCE_H
#define EFFECT_VULKAN_RENDER_INSTANCE_H

#include "effect/common.h"
#include <vulkan/vulkan.hpp>
namespace effect::api::vulkan {

struct RenderInstanceBlock {
    vk::DeviceAddress byte_offset;
    uint32_t first_instance;
    vk::DeviceSize size_bytes;
    uint64_t size;
    uint32_t count;
    MeshID mesh;
};

} // namespace effect::api::vulkan

#endif
