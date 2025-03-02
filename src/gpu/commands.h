#ifndef EFFECT_GPU_COMMANDS_H
#define EFFECT_GPU_COMMANDS_H

#include "effect_debug.h"
#include "vulkan_handles.h"
#include <functional>
#include <queue>
#include <unordered_map>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {

// for use by command pool builder and command pool
std::vector<vk::CommandBuffer> allocate_command_buffers(
    vk::Device device, vk::CommandPool cmd_pool, uint32_t buffer_count,
    vk::CommandBufferLevel buffer_level, void* next = nullptr);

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

// command buffers pre allocated here upon command pool creation
class CommandPoolBuilder {
  public:
    CommandPoolBuilder& set_queue_family_index(uint32_t queue_family_index);
    CommandPoolBuilder& set_flags(vk::CommandPoolCreateFlagBits flags);
    CommandPoolBuilder& set_next(void* next);
    CommandPool build(vk::Device device);

    uint32_t queue_family_index{};
    vk::CommandPoolCreateFlagBits flags{};
    void* next{nullptr};

  private:
    std::vector<vk::CommandBuffer> allocate_buffers(vk::CommandPool pool,
                                                    vk::Device device);
};

} // namespace effect

#endif
