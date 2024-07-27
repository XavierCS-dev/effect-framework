#ifndef EFFECT_IMMEDIATE_SUBMIT_H
#define EFFECT_IMMEDIATE_SUBMIT_H

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {
struct ImmediateSubmit {
    vk::Fence fence;
    vk::CommandBuffer command_buffer;
    vk::CommandPool command_pool;
};
} // namespace effect

#endif
