#ifndef EFFECT_GPU_SUBMISSION_H
#define EFFECT_GPU_SUBMISSION_H

#include "effect_debug.h"
#include "immediate_submit.h"
#include "types.h"
#include "vulkan_handles.h"
#include <functional>
#include <unordered_map>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {
void immediate_submit_cmd(
    std::function<void(vk::CommandBuffer command_buffer)> &&function,
    VulkanHandles &handles, ImmediateSubmit &immediate_submit);

class CommandPool {
  public:
    void reset_buffers(VulkanHandles &handles);
    // Only records the command buffer rather than submitting it
    EffectError
    write_buffer(uint32_t index,
                 std::function<EffectError(vk::CommandBuffer)> recording,
                 VulkanHandles &handles);
    // Command buffers all submitted with one fence and one submit info
    EffectError submit();

    uint32_t buffer_count();
    /// Returns whether a buffer is currently being written to based on fence
    /// status
    bool busy(uint32_t index);

  private:
    vk::Fence fence;
    vk::CommandPool command_pool;
    // vector for now..maybe hashmap later
    std::vector<vk::CommandBuffer> command_buffers;
};

class CommandSubmission {
  public:
    /// Write to all command buffers and submit them
    EffectError submit_buffers(VulkanHandles &handles);
    bool busy(ThreadID thread_id, uint32_t buffer_id);

  private:
    struct CommandBufferWrite {
        std::function<EffectError(vk::CommandBuffer)> func;
        ThreadID thread_id;
        uint32_t buffer_id;
    };
    std::vector<CommandBufferWrite> writes;
    std::unordered_map<ThreadID, CommandPool> command_pools;
};

} // namespace effect

#endif
