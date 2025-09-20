#ifndef EFFECT_VULKAN_QUEUE_H
#define EFFECT_VULKAN_QUEUE_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/queue/frame.h"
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

    void write_buffer();
    void write_texture();
    void submit(Frame& frame);
    void idle();

    void destroy(vk::Device device);

  private:
    // Frames in flight
    uint64_t m_frame{0};
    vk::Semaphore m_render_semaphore{nullptr};
    vk::Semaphore m_acquire_semaphore{nullptr};
    vk::Queue m_queue{};
    uint32_t m_queue_family{};
};

} // namespace effect::api::vulkan

#endif
