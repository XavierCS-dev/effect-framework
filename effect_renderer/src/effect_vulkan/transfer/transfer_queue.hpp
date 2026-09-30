#ifndef EFFECT_VULKAN_TRANSFER_QUEUE_HPP
#define EFFECT_VULKAN_TRANSFER_QUEUE_HPP

#include "effect_common/util/util_macros.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/util/util.hpp"
#include "vulkan/vulkan.hpp"
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <source_location>
#include <stop_token>
#include <thread>
#include <utility>
#include <vulkan/vulkan.hpp>

namespace effect::renderer::vulkan {

struct Job {
    std::function<void()> job;
    uint64_t wait_value;
};

struct WorkerData {
    std::condition_variable cv{};
    std::mutex mutex{};
    std::jthread worker{};
};

class Queue;

class TransferQueue {
  public:
    GETTER(timeline_semaphore)
    GETTER(semaphore_target)

    TransferQueue(vk::Device device, vk::Queue queue,
                  vk::Semaphore timeline_semaphore,
                  UnmanagedBuffer staging_buffer,
                  UnmanagedBuffer instant_buffer, vk::Fence instant_fence,
                  vk::CommandPool cmd_pool,
                  std::vector<vk::CommandBuffer> cmd_buffers)
        : m_device{device}, m_queue{queue},
          m_timeline_semaphore{timeline_semaphore},
          m_staging_buffer{std::move(staging_buffer)},
          m_instant_buffer{std::move(instant_buffer)},
          m_instant_fence{instant_fence}, m_cmd_pool{cmd_pool},
          m_free_cmds{std::move(cmd_buffers)},
          m_worker_data{WorkerData{.cv = {},
                                   .mutex = {},
                                   .worker = std::jthread(std::bind_front(
                                       &TransferQueue::m_run_worker, this))}} {}

    // Initialising the thread in the constructor should be okay in theory as
    // long as it is constructed inside a unique ptr with make unique
    /* void init() {
        m_worker_data.worker =
            std::jthread(std::bind_front(&TransferQueue::m_run_worker, this));
    } */

    static std::unique_ptr<TransferQueue> build(const Device& device,
                                                const Queue& queue);

    TransferQueue(const TransferQueue&) = delete;
    TransferQueue& operator=(const TransferQueue&) = delete;
    TransferQueue(TransferQueue&&) = delete;
    TransferQueue& operator=(TransferQueue&&) = delete;
    ~TransferQueue() = default;

    void transfer(const Device& device, std::span<const std::byte> data,
                  UnmanagedBuffer& dst, uint64_t dst_offset_bytes);
    /// Fast transfer path for Datra that is per FiF, must NOT be used for
    /// images, vertex buffers, etc
    void transfer_copy_less(const Device& device,
                            std::span<const std::byte> data,
                            UnmanagedBuffer& dst, uint64_t dst_offset_bytes);

    void transfer_image(const Device& device, std::span<const std::byte> data,
                        Image& dst, vk::ImageLayout src_layout,
                        vk::ImageLayout dst_layout);

    void generate_mips(const Device& device, Image& image,
                       vk::ImageLayout layout);

    void copy_buffers(const Device& device, UnmanagedBuffer& src,
                      UnmanagedBuffer& dst, size_t src_offset_bytes,
                      size_t dst_offset_bytes, size_t size_bytes);

    void copy_vk_buffers(const Device& device, vk::Buffer src, vk::Buffer dst,
                         size_t src_offset_bytes, size_t dst_offset_bytes,
                         size_t size_bytes);

    void resize_buffer(const Device& device, UnmanagedBuffer& buffer,
                       size_t length);

    void wait_idle(const Device& device) const;

    /// Reset transfer frame buffer offset and set flight index
    /// reset instance staging buffer offset too
    void begin_frame(uint64_t flight_index);
    void destroy(const Device& device);

  private:
    void m_schedule_job(Job job);
    void m_run_worker(std::stop_token stop_token);
    vk::CommandBuffer m_get_cmd(const Device& device);
    uint64_t m_next_target() { return ++m_semaphore_target; }
    void m_resize_instant_buffer(const Device& device, uint64_t data_bytes);
    vk::Device m_device{nullptr};
    vk::Queue m_queue{nullptr};
    vk::Semaphore m_timeline_semaphore{nullptr};
    UnmanagedBuffer m_staging_buffer;
    uint64_t m_staging_offset{0};
    UnmanagedBuffer m_instant_buffer;
    vk::Fence m_instant_fence;
    uint64_t m_instant_offset{0};
    vk::CommandPool m_cmd_pool;
    // CMD vectors to be used from the main thread only!!!
    std::vector<vk::CommandBuffer> m_free_cmds{};
    std::vector<vk::CommandBuffer> m_used_cmds{};
    uint64_t m_semaphore_target{0};
    std::deque<Job> m_jobs{};
    uint64_t m_flight_index{0};
    WorkerData m_worker_data{};
};

} // namespace effect::renderer::vulkan

#endif
