#ifndef EFFECT_VULKAN_TRANSFER_QUEUE_H
#define EFFECT_VULKAN_TRANSFER_QUEUE_H

/*
#include "effect/util/util_macros.h"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/device/device.h"
#include "vulkan/vulkan.hpp"
#include <atomic>
#include <cstddef>
#include <functional>
#include <utility>
#include <vector>
#include <vulkan/vulkan.hpp>

namespace effect::api::vulkan {

struct DirectTransferInfo {
    std::function<void()> transfer;
    vk::BufferMemoryBarrier2 barrier;
};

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

    TransferQueue(const TransferQueue&) = delete;
    TransferQueue& operator=(const TransferQueue&) = delete;
    TransferQueue& operator=(TransferQueue&&) = delete;
    TransferQueue(TransferQueue&& other)
        : m_queue{std::exchange(other.m_queue, nullptr)},
          m_queue_family{other.m_queue_family}, m_has_queue{other.m_has_queue},
          m_timeline_semaphore{
              std::exchange(other.m_timeline_semaphore, nullptr)},
          m_pool{std::exchange(other.m_pool, nullptr)},
          m_cmd{std::exchange(other.m_cmd, nullptr)},
          m_target_index{other.m_target_index},
          m_indirect_jobs{std::move(other.m_indirect_jobs)},
          m_direct_jobs{std::move(other.m_direct_jobs)} {}
    ~TransferQueue() = default;

    // No point having one for staging specifically, as its a single buffer to
    // buffer copy
    // Create a new buffer, and return it back. The old contents won't but
    // copied over until a submit has finished
    template <typename T>
    Buffer<T> resize_buffer(Buffer<T> buffer, size_t new_size,
                            vk::BufferMemoryBarrier2 memory_barrier,
                            bool copy_data = true);

    // Need to figure out ownership, lifetime etc
    // Will need to spin up a thread for uma copies
    // Maybe choices left up to data writert
    void
    queue_indirect_transfer(std::function<void(vk::CommandBuffer)> transfer);
    void queue_direct_transfer(std::function<void()> transfer,
                               vk::BufferMemoryBarrier2 barrier);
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
    std::vector<std::function<void(vk::CommandBuffer)>> m_indirect_jobs{};
    std::vector<DirectTransferInfo> m_direct_jobs{};
};

} // namespace effect::api::vulkan
*/

#endif
