#ifndef EFFECT_COMMAND_POOL_H
#define EFFECT_COMMAND_POOL_H

#include "effect_debug.h"
#include "vulkan_handles.h"
#include <functional>
#include <queue>
namespace effect {

class CommandPool {
  public:
    // Reset all command buffers in the command pool and mark them as available
    // Wait for previous submits to complete
    void reset_buffers(VulkanHandles& handles);
    // Only records the command buffer rather than submitting it, write to any
    // available command buffer
    EffectError record(std::function<EffectError(vk::CommandBuffer)> recording,
                       VulkanHandles& handles);

    // Submit commands to GPU
    EffectError submit(VulkanHandles& handles,
                       vk::PipelineStageFlagBits2 stage_flags);

    CommandPool() {};

    CommandPool(vk::Semaphore timeline_semaphore, vk::CommandPool command_pool,
                std::queue<vk::CommandBuffer> available_buffers)
        : m_timeline_semaphore{timeline_semaphore},
          m_command_pool{command_pool}, m_available_buffers{available_buffers} {
    }

    // Wait until the pool has finished submission, ie stall host thread until
    // semaphore_base_val == semaphore val
    void wait_on_pool();

    uint32_t buffer_count();

    void destroy(vk::Device device);

  private:
    vk::Semaphore m_timeline_semaphore;
    uint64_t m_semaphore_base_val{0};
    vk::CommandPool m_command_pool;
    // vector for now..maybe hashmap later
    std::vector<vk::CommandBuffer> m_busy_buffers{}; // submitted
    std::vector<vk::CommandBuffer>
        m_staged_buffers{}; // written to but not submitted
    std::queue<vk::CommandBuffer> m_available_buffers;
};

} // namespace effect

#endif
