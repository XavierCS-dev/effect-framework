#ifndef EFFECT_VULKAN_TRANSFER_QUEUE_H
#define EFFECT_VULKAN_TRANSFER_QUEUE_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/device/device.h"
#include "vulkan/vulkan.hpp"
#include <atomic>
#include <functional>
#include <utility>
#include <vector>
#include <vulkan/vulkan.hpp>

namespace effect::api::vulkan {

class TransferQueue {
  public:
    GETTER(timeline_semaphore)
    GETTER(target_index)

    TransferQueue(vk::Queue queue, uint32_t queue_family, bool has_queue,
                  vk::Semaphore timeline_semaphore,
                  vk::CommandPool command_pool,
                  vk::CommandBuffer command_buffer)
        : m_queue{queue}, m_queue_family{queue_family}, m_has_queue{has_queue},
          m_timeline_semaphore{timeline_semaphore}, m_pool{command_pool},
          m_cmd{command_buffer} {}

    // Need to figure out ownership, lifetime etc
    // Will need to spin up a thread for uma copies
    // Maybe choices left up to data writert
    void
    queue_indirect_transfer(std::function<void(vk::CommandBuffer)> transfer);
    void queue_direct_transfer(std::function<void()> transfer,
                               vk::MemoryBarrier2 barrier);
    void submit();
    void destroy(const Device& device);

  private:
    vk::Queue m_queue{};
    uint32_t m_queue_family{};
    bool m_has_queue{};
    vk::Semaphore m_timeline_semaphore{};
    vk::CommandPool m_pool{};
    vk::CommandBuffer m_cmd{};
    uint64_t m_target_index{};
    std::vector<
        std::pair<std::function<void(vk::CommandBuffer)>, vk::MemoryBarrier2>>
        m_indirect_jobs{};
    std::vector<std::function<void()>> m_direct_jobs{};
};

} // namespace effect::api::vulkan

#endif
