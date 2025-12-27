#ifndef EFFECT_VULKAN_TRANSFER_QUEUE_H
#define EFFECT_VULKAN_TRANSFER_QUEUE_H

#include "vulkan/vulkan.hpp"
#include <atomic>
#include <functional>
#include <vector>
#include <vulkan/vulkan.hpp>

namespace effect::api::vulkan {

class TransferQueue {
  public:
    TransferQueue(vk::Queue queue, uint32_t queue_family, bool has_queue,
                  vk::Semaphore timeline_semaphore,
                  vk::CommandPool command_pool,
                  vk::CommandBuffer command_buffer)
        : m_queue{queue}, m_queue_family{queue_family}, m_has_queue{has_queue},
          m_timeline_semaphore{timeline_semaphore}, m_pool{command_pool},
          m_cmd{command_buffer} {}

  private:
    // ThreadPool m_thread_pool;
    vk::Queue m_queue{};
    vk::Semaphore m_timeline_semaphore{};
    vk::CommandPool m_pool{};
    // One should be okay for now
    vk::CommandBuffer m_cmd{};
    // An issue will be interleaved queue and non queue submissions here
    std::atomic<uint64_t> m_submit_index{};
    std::vector<std::function<void(vk::CommandBuffer)>> m_jobs{};
    uint32_t m_queue_family{};
    bool m_has_queue{};
};

} // namespace effect::api::vulkan

#endif
