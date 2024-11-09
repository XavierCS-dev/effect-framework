#ifndef EFFECT_GPU_SUBMISSION_H
#define EFFECT_GPU_SUBMISSION_H

#include "immediate_submit.h"
#include "vulkan_handles.h"
#include <functional>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {
void immediate_submit_cmd(
    std::function<void(vk::CommandBuffer command_buffer)> &&function,
    VulkanHandles &handles, ImmediateSubmit &immediate_submit);

}

#endif
