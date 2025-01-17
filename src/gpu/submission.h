#ifndef EFFECT_GPU_SUBMISSION_H
#define EFFECT_GPU_SUBMISSION_H

#include "effect_debug.h"
#include "immediate_submit.h"
#include "vulkan_handles.h"
#include <functional>
#include <queue>
#include <unordered_map>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

// TODO: Go through all the code below and change and remove accordigng to plan

/*
PLAN:

1. Request command buffer from pool
1.5. If no command buffers available, allocate one.
2. Return command buffer
3. Record command buffer.
4. Repeat 1-3 until all commands necessary, gui, textures, vertices etc are
submitted.
5. submit all command buffers together, with semaphore to prevent early draw
call and fence before reset.
6. Rest command pool.
7. Repeat from step 1.
*/

namespace effect {

void immediate_submit_cmd(
    std::function<void(vk::CommandBuffer command_buffer)>&& function,
    VulkanHandles& handles, ImmediateSubmit& immediate_submit);

// for use by command pool builder and command pool
std::vector<vk::CommandBuffer> allocate_command_buffers(
    vk::Device device, vk::CommandPool cmd_pool, uint32_t buffer_count,
    vk::CommandBufferLevel buffer_level, void* pnext = nullptr);

class CommandPool {
  public:
    // Reset all command buffers in the command pool and mark them as available
    void reset_buffers(VulkanHandles& handles);
    // Only records the command buffer rather than submitting it, write to any
    // available command buffer
    EffectError
    write_buffer(std::function<EffectError(vk::CommandBuffer)> recording,
                 VulkanHandles& handles);
    // Command buffers all submitted with one fence and one submit info and
    // sempahore
    // submit all buffers at once, maybe create a function that submits them in
    // order too..? reset all buffers
    EffectError submit(VulkanHandles& handles);

    CommandPool(vk::Semaphore timeline_semaphore, vk::CommandPool command_pool,
                std::queue<vk::CommandBuffer> available_buffers)
        : timeline_semaphore{timeline_semaphore}, command_pool{command_pool},
          available_buffers{available_buffers} {}

    uint32_t buffer_count();

    // returns true if any command buffers are still being written to or are
    // executing
    bool busy();

    void destroy(vk::Device device);

  private:
    vk::Semaphore timeline_semaphore;
    uint64_t semaphore_base_val{0};
    vk::CommandPool command_pool;
    // vector for now..maybe hashmap later
    std::vector<vk::CommandBuffer> busy_buffers{}; // submitted
    std::vector<vk::CommandBuffer>
        staged_buffers{}; // written to but not submitted
    std::queue<vk::CommandBuffer> available_buffers;
};

// command buffers pre allocated here upon command pool creation
class CommandPoolBuilder {
  public:
    CommandPoolBuilder& set_queue_family_index(uint32_t queue_family_index);
    CommandPoolBuilder& set_flags(vk::CommandPoolCreateFlagBits flags);
    CommandPoolBuilder& set_pnext(void* pnext);

    uint32_t queue_family_index{};
    vk::CommandPoolCreateFlagBits flags{};
    void* pnext{nullptr};

  private:
    std::vector<vk::CommandBuffer> allocate_buffers(vk::CommandPool pool,
                                                    vk::Device device);
    CommandPool build(vk::Device device);
};

} // namespace effect

#endif
