#ifndef EFFECT_VULKAN_RENDER_OBJECT_H
#define EFFECT_VULKAN_RENDER_OBJECT_H

#include "effect_vulkan/common.h"
#include "glm/ext/matrix_float4x4.hpp"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

// Think of this as an entity or instance to be drawn
// This is rebuilt every frame
// For now these render objects will be drawn one at a time
// after the frame graph is working, they will be done in one draw call,
// and thus the contents here will need to change
struct RenderObject {
    vk::Pipeline pipeline{};
    vk::PipelineLayout layout{};
    glm::mat4 transform{};
    uint32_t index_count{};
    uint32_t index_offset{};
    vk::DeviceAddress vertex_buffer_address{};
};

} // namespace effect::api::vulkan

#endif
