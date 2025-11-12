#ifndef EFFECT_VULKAN_QUEUE_H
#define EFFECT_VULKAN_QUEUE_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/frame/frame.h"
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

// I don't think the queue should have to wait on the timeline semaphore CPU
// side
class Queue {
  public:
    GETTER_PRIVATE(queue)
    GETTER_PRIVATE(queue_family)

    Queue(vk::Queue queue, uint32_t queue_family)
        : m_queue{queue}, m_queue_family{queue_family} {}

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
    Queue(Queue&& other) noexcept
        : m_queue{std::exchange(other.m_queue, nullptr)},
          m_queue_family{other.queue_family()} {}
    Queue& operator=(Queue&&) = delete;
    ~Queue() = default;

    void submit(Frame& frame) const;
    void idle() const;

  private:
    vk::Queue m_queue{};
    uint32_t m_queue_family{};
};

} // namespace effect::api::vulkan

#endif
