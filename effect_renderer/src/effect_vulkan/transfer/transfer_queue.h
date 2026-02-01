#ifndef EFFECT_VULKAN_TRANSFER_QUEUE_H
#define EFFECT_VULKAN_TRANSFER_QUEUE_H

#include "effect_common/util/util_macros.hpp"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/image.h"
#include "vulkan/vulkan.hpp"
#include <array>
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <functional>
#include <mutex>
#include <queue>
#include <thread>
#include <utility>
#include <vulkan/vulkan.hpp>

namespace effect::api::vulkan {

struct Job {
    std::function<void()> job;
    uint64_t wait_value;
};

// Temporary, so we don't import the real buffer
// The "real" buffer will just contain an ID in the future, + any other
// information the transfer system needs

struct TransferFrame {
    TransferFrame(UnmanagedBuffer<uint8_t> staging_buffer,
                  UnmanagedBuffer<uint8_t> instant_buffer,
                  vk::Fence instant_fence)
        : staging_buffer{std::move(staging_buffer)},
          instant_buffer{std::move(instant_buffer)},
          instant_fence{std::move(instant_fence)} {}
    UnmanagedBuffer<uint8_t> staging_buffer;
    uint64_t offset_bytes{0};
    UnmanagedBuffer<uint8_t> instant_buffer;
    vk::Fence instant_fence;
    uint64_t instant_offset{0};
};

class TransferQueue {
  public:
    GETTER(timeline_semaphore)
    GETTER(semaphore_target)

    TransferQueue(vk::Device device, vk::Queue queue, vk::CommandPool cmd_pool,
                  std::vector<vk::CommandBuffer> cmd_buffers,
                  std::array<TransferFrame, FRAMES_IN_FLIGHT> transfer_frames,
                  vk::Semaphore timeline_semaphore)
        : m_device{device}, m_queue{queue}, m_cmd_pool{cmd_pool},
          m_free_cmds{std::move(cmd_buffers)},
          m_transfer_frames{std::move(transfer_frames)},
          m_timeline_semaphore{timeline_semaphore} {
        m_worker = std::thread(&TransferQueue::m_run_worker, this);
    }

    /// Offset is element offset
    template <typename T>
    void transfer(const Device& device, std::span<T> data,
                  UnmanagedBuffer<T>& dst, uint64_t dst_offset);
    /// Fast transfer path for Datra that is per FiF, must NOT be used for
    /// images, vertex buffers, etc
    template <typename T>
    void transfer_copy_less(const Device& device, std::span<T> data,
                            UnmanagedBuffer<T>& dst, uint64_t dst_offset);

    void transfer_image(const Device& device, std::span<uint8_t> data,
                        Image& dst, vk::ImageLayout src_layout,
                        vk::ImageLayout dst_layout);

    /// Offset is element offset
    template <typename T, typename U>
    void copy_buffers(const Device& device, UnmanagedBuffer<T>& src,
                      UnmanagedBuffer<U>& dst, uint64_t src_offset_bytes,
                      uint64_t dst_offset_bytes, uint64_t size_bytes);

    template <typename T>
    UnmanagedBuffer<T> resize_buffer(const Device& device,
                                     UnmanagedBuffer<T>& buffer,
                                     uint64_t length);

    /// Reset transfer frame buffer offset and set flight index
    /// reset instance staging buffer offset too
    void begin_frame(uint64_t flight_index);
    void destroy(const Device& device);

  private:
    void m_schedule_job(Job job);
    void m_run_worker();
    vk::CommandBuffer m_get_cmd(const Device& device);
    uint64_t m_next_target() { return ++m_semaphore_target; }

    vk::Device m_device;
    vk::Queue m_queue;
    vk::CommandPool m_cmd_pool;
    // CMD vectors to be used from the main thread only!!!
    std::vector<vk::CommandBuffer> m_free_cmds{};
    std::vector<vk::CommandBuffer> m_used_cmds{};
    // Instead have transfer frames with each staging buffer also having a
    // pointer
    std::array<TransferFrame, FRAMES_IN_FLIGHT> m_transfer_frames;
    vk::Semaphore m_timeline_semaphore;
    uint64_t m_semaphore_target;
    std::deque<Job> m_jobs{};
    std::condition_variable m_cv{};
    std::mutex m_mutex{};
    std::thread m_worker{};
    bool m_worker_running{true};
    uint64_t m_flight_index;
};

} // namespace effect::api::vulkan

#endif
