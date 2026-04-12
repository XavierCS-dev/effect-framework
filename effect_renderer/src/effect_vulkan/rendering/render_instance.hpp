#ifndef EFFECT_VULKAN_RENDER_INSTANCE_HPP
#define EFFECT_VULKAN_RENDER_INSTANCE_HPP

#include <effect_renderer/common.h>
#include <vulkan/vulkan.hpp>
namespace effect::renderer::vulkan {

struct RenderInstanceBlock {
    uint32_t first_instance;
    uint32_t count;
    EfeMeshID mesh;
};

} // namespace effect::renderer::vulkan

#endif
