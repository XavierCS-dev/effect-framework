#ifndef EFFECT_COMMAND_POOL_H
#define EFFECT_COMMAND_POOL_H

#include "effect_debug.h"
#include "util_macros.h"
#include "vulkan_handles.h"
#include <cstdint>
#include <deque>
#include <functional>
#include <queue>
#include <vector>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

// It is expected this will be contained within a frames in flight structure /
// class
class CommandPool {
  public:
    GETTER(timeline_semaphore)
    GETTER(semaphore)
    uint32_t buffer_count();
    // Record a command buffer. Takes additional semaphores to wait on before
    // the next submit
    EffectError record(std::function<EffectError(vk::CommandBuffer)> recording,
                       std::span<vk::SemaphoreSubmitInfo> semaphores = {});

    EffectError submit(VulkanHandles& handles);

    CommandPool(vk::Semaphore timeline_semaphore,
                vk::Semaphore regular_semaphore, vk::CommandPool command_pool,
                std::vector<vk::CommandBuffer> free_buffers,
                vk::CommandBuffer active_buffer)
        : m_timeline_semaphore{timeline_semaphore},
          m_semaphore{regular_semaphore}, m_command_pool{command_pool},
          m_free_buffers{free_buffers}, m_active_buffer{active_buffer} {}

    void reset_buffers(VulkanHandles& handles);

    // Wait on timeline semaphore to complete
    void destroy(VulkanHandles& handles);

  private:
    vk::Semaphore m_timeline_semaphore;
    vk::Semaphore m_semaphore;
    vk::CommandPool m_command_pool;
    uint64_t m_semaphore_base{};
    std::vector<vk::CommandBuffer> m_submitted_buffers{};
    // ENSURE THINGS ARE SUBMITTED IN ORDER
    std::queue<vk::CommandBuffer> m_written_buffers{};
    std::vector<vk::CommandBuffer> m_free_buffers{};
    // Additional semaphore to wait on before submitting.
    std::vector<vk::SemaphoreSubmitInfo> m_additional_waits{};
    vk::CommandBuffer m_active_buffer{nullptr};
};

/*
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

    GETTER(timeline_semaphore)

    CommandPool() {};

    CommandPool(vk::Semaphore timeline_semaphore, vk::CommandPool command_pool,
                std::queue<vk::CommandBuffer> available_buffers)
        : m_timeline_semaphore{timeline_semaphore},
          m_command_pool{command_pool}, m_available_buffers{available_buffers} {
    }

    uint32_t buffer_count();

    void destroy(VulkanHandles& handles);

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
*/

} // namespace effect

#endif
