#ifndef EFFECT_VULKAN_QUEUE_HPP
#define EFFECT_VULKAN_QUEUE_HPP

#include "effect_common/util/util_macros.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include <functional>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::renderer::vulkan {

struct QueueDesc {
    const Device& device;
};

class Queue {
  public:
    GETTER(queue)
    GETTER(queue_family)
    GETTER(instant_cmd)

    Queue(vk::Queue queue, uint32_t queue_family, vk::CommandBuffer cmd,
          vk::CommandPool pool)
        : m_queue{queue}, m_queue_family{queue_family}, m_instant_cmd{cmd},
          m_instant_pool{pool} {}

    static Queue build(const QueueDesc& desc);

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
    Queue(Queue&& other) noexcept
        : m_queue{std::exchange(other.m_queue, nullptr)},
          m_queue_family{other.queue_family()},
          m_instant_cmd(std::exchange(other.m_instant_cmd, nullptr)),
          m_instant_pool{std::exchange(other.m_instant_pool, nullptr)} {}
    Queue& operator=(Queue&&) = delete;
    ~Queue() = default;

    void submit(const Device& device, Frame& frame,
                const TransferQueue* transfer_queue) const;
    void submit_temporary(Frame& frame) const;
    void instant_submit(const Device& device,
                        std::function<void(vk::CommandBuffer)> recording) const;
    void destroy(const Device& device);
    void idle() const;

  private:
    vk::Queue m_queue{};
    uint32_t m_queue_family{};
    vk::CommandBuffer m_instant_cmd{};
    vk::CommandPool m_instant_pool{};
};

} // namespace effect::renderer::vulkan

#endif
