#ifndef EFFECT_VULKAN_TRANSFER_QUEUE_H
#define EFFECT_VULKAN_TRANSFER_QUEUE_H

#include "effect_common/util/util_macros.hpp"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/buffers/buffer_build.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/image.h"
#include "effect_vulkan/util/util.h"
#include "vulkan/vulkan.hpp"
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <print>
#include <source_location>
#include <stop_token>
#include <thread>
#include <utility>
#include <vulkan/vulkan.hpp>

namespace effect::api::vulkan {

struct Job {
    std::function<void()> job;
    uint64_t wait_value;
};

struct WorkerData {
    std::condition_variable cv{};
    std::mutex mutex{};
    std::jthread worker{};
};

// Temporary, so we don't import the real buffer
// The "real" buffer will just contain an ID in the future, + any other
// information the transfer system needs

struct TransferFrame {
    TransferFrame(UnmanagedBuffer<uint8_t> staging_buffer,
                  UnmanagedBuffer<uint8_t> instant_buffer,
                  vk::Fence instant_fence, vk::CommandPool cmd_pool,
                  std::vector<vk::CommandBuffer> cmds)
        : staging_buffer{std::move(staging_buffer)},
          instant_buffer{std::move(instant_buffer)},
          instant_fence{std::move(instant_fence)}, cmd_pool{cmd_pool},
          free_cmds{std::move(cmds)} {}
    UnmanagedBuffer<uint8_t> staging_buffer;
    uint64_t offset_bytes{0};
    UnmanagedBuffer<uint8_t> instant_buffer;
    vk::Fence instant_fence;
    uint64_t instant_offset{0};
    vk::CommandPool cmd_pool;
    // CMD vectors to be used from the main thread only!!!
    std::vector<vk::CommandBuffer> free_cmds{};
    std::vector<vk::CommandBuffer> used_cmds{};
};

class Queue;

struct TransferQueueDesc {
    const Device& device;
    Queue& queue;
};

class TransferQueue {
  public:
    GETTER(timeline_semaphore)
    GETTER(semaphore_target)

    TransferQueue(vk::Device device, vk::Queue queue,
                  std::vector<TransferFrame> transfer_frames,
                  vk::Semaphore timeline_semaphore)
        : m_device{device}, m_queue{queue},
          m_transfer_frames{std::move(transfer_frames)},
          m_timeline_semaphore{timeline_semaphore},
          m_worker_data{std::make_unique<WorkerData>()} {}

    static std::unique_ptr<TransferQueue> build(const TransferQueueDesc& desc);

    TransferQueue(const TransferQueue&) = delete;
    TransferQueue& operator=(const TransferQueue&) = delete;
    TransferQueue(TransferQueue&&) = delete;
    TransferQueue& operator=(TransferQueue&&) = delete;
    ~TransferQueue() = default;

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

    void wait_idle(const Device& device) const;

    /// Reset transfer frame buffer offset and set flight index
    /// reset instance staging buffer offset too
    void begin_frame(uint64_t flight_index);
    void destroy(const Device& device);
    void init() {
        // This becomes invalid upon move
        m_worker_data->worker =
            std::jthread(&TransferQueue::m_run_worker, this);
    }

  private:
    void m_schedule_job(Job job);
    void m_run_worker(std::stop_token stop_token);
    vk::CommandBuffer m_get_cmd(const Device& device);
    uint64_t m_next_target() { return ++m_semaphore_target; }
    void m_resize_instant_buffer(const Device& device, uint64_t data_bytes);
    vk::Device m_device{nullptr};
    vk::Queue m_queue{nullptr};
    // Instead have transfer frames with each staging buffer also having a
    // pointer
    std::vector<TransferFrame> m_transfer_frames{};
    vk::Semaphore m_timeline_semaphore{nullptr};
    uint64_t m_semaphore_target{0};
    std::deque<Job> m_jobs{};
    std::unique_ptr<WorkerData> m_worker_data{};
    uint64_t m_flight_index{0};
};

template <typename T, typename U>
void TransferQueue::copy_buffers(const Device& device, UnmanagedBuffer<T>& src,
                                 UnmanagedBuffer<U>& dst,
                                 uint64_t src_offset_bytes,
                                 uint64_t dst_offset_bytes,
                                 uint64_t size_bytes) {
    auto semaphore_target = m_semaphore_target;
    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
    vk::CommandBuffer cmd = m_get_cmd(device);
    cmd.begin(begin_info);
    auto region = vk::BufferCopy2{}
                      .setSrcOffset(src_offset_bytes)
                      .setDstOffset(dst_offset_bytes)
                      .setSize(size_bytes);
    auto buffer_copy = vk::CopyBufferInfo2{}
                           .setSrcBuffer(src.buffer())
                           .setDstBuffer(dst.buffer())
                           .setRegions(region);
    cmd.copyBuffer2(buffer_copy);
    cmd.end();

    auto buffer_submit_info =
        vk::CommandBufferSubmitInfo{}.setCommandBuffer(cmd);
    auto semaphore_wait_info =
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(m_timeline_semaphore)
            .setValue(semaphore_target)
            .setStageMask(vk::PipelineStageFlagBits2::eTransfer);
    auto semaphore_signal_info =
        vk::SemaphoreSubmitInfo{}
            .setSemaphore(m_timeline_semaphore)
            .setValue(m_next_target())
            .setStageMask(vk::PipelineStageFlagBits2::eTransfer);

    auto submit_info = vk::SubmitInfo2{}
                           .setCommandBufferInfos(buffer_submit_info)
                           .setWaitSemaphoreInfos(semaphore_wait_info)
                           .setSignalSemaphoreInfos(semaphore_signal_info);
    m_queue.submit2(submit_info);
    // next target doesn't need to be called here as it was already called above
    // in setting the signal semaphore value
}

template <typename T>
UnmanagedBuffer<T> TransferQueue::resize_buffer(const Device& device,
                                                UnmanagedBuffer<T>& buffer,
                                                uint64_t length) {
    auto new_buffer =
        Buffer<T>::build_unmanaged(BufferDesc{.device = device,
                                              .initial_size = length,
                                              .type = buffer.m_buffer_type});
    auto length_bytes = length * sizeof(T);
    auto size = length_bytes >= buffer.m_allocation_info.size
                    ? buffer.m_allocation_info.size
                    : length_bytes;
    copy_buffers(device, buffer, new_buffer, 0, 0, size);
    // TODO: Problem here is that function must be copyable..not possible if it
    // owns the buffer. Only solution is to store these buffers in possibly a
    // genvec.. Temporary fix here, but ugly...another synchronisation issue
    // elsewhere too.. Probably also a memory bug as the moved buffer goes out
    // of scope, and any uses of it (eg accessing allocation in the future, are
    // UB!)
    m_schedule_job(
        {[allocator = device.allocator(), old_allocation = buffer.m_allocation,
          old_buffer = buffer.m_buffer] mutable {
             vmaDestroyBuffer(allocator, old_buffer, old_allocation);
         },
         m_semaphore_target});
    m_next_target();
    return new_buffer;
}

template <typename T>
void TransferQueue::transfer_copy_less(const Device& device, std::span<T> data,
                                       UnmanagedBuffer<T>& dst,
                                       uint64_t dst_offset) {
    auto wait = m_semaphore_target;
    if (dst.host_visible()) {
        auto job = [allocator = device.allocator(),
                    allocation = dst.m_allocation, buffer = dst.m_buffer,
                    data = data.data(), offset = dst_offset,
                    size = data.size_bytes()]() {
            vmaCopyMemoryToAllocation(allocator, data, allocation, offset,
                                      size);
        };
        m_schedule_job({.job = job, .wait_value = wait});
        m_next_target();
        return;
    } else {
        auto& frame = m_transfer_frames[m_flight_index];
        auto& staging_buffer = frame.staging_buffer;
        auto& buffer_offset = frame.offset_bytes;
        if (staging_buffer.m_allocation_info.size <
            data.size_bytes() + buffer_offset) {
            staging_buffer = resize_buffer(device, staging_buffer,
                                           buffer_offset + data.size_bytes());
        }
        auto job = [allocator = device.allocator(),
                    allocation = staging_buffer.m_allocation,
                    buffer = dst.m_buffer, data = data.data(),
                    offset = buffer_offset, size = data.size_bytes()]() {
            vmaCopyMemoryToAllocation(allocator, data, allocation, offset,
                                      size);
        };

        m_schedule_job({.job = job, .wait_value = m_semaphore_target});
        m_next_target();

        // buffer_offset is bytes, so no conversion required
        copy_buffers(device, staging_buffer, dst, buffer_offset,
                     dst_offset * sizeof(T), data.size_bytes());
        buffer_offset += data.size_bytes();
        buffer_offset = 256u * (((buffer_offset) + 255u) / 256u);
    }
}

template <typename T>
void TransferQueue::transfer(const Device& device, std::span<T> data,
                             UnmanagedBuffer<T>& dst, uint64_t dst_offset) {

    if (dst.host_visible()) {
        // Unfortunate, but necessary for data that is not per FiF. Per FiF
        // should be using copy less anyway.
        device.device().waitIdle();

        vmaCopyMemoryToAllocation(device.allocator(), data.data(),
                                  dst.m_allocation, dst_offset,
                                  data.size_bytes());
    } else {
        auto& frame = m_transfer_frames[m_flight_index];
        auto instant_staging_size_needed =
            data.size_bytes() + frame.instant_offset;
        m_resize_instant_buffer(device, instant_staging_size_needed);
        vmaCopyMemoryToAllocation(device.allocator(), data.data(),
                                  frame.instant_buffer.m_allocation,
                                  frame.instant_offset, data.size_bytes());
        // Unfortunate, but necessary for data that is not per FiF. Per FiF
        // should be using copy less anyway.
        device.device().waitIdle();
        copy_buffers(device, frame.instant_buffer, dst, frame.instant_offset,
                     dst_offset, data.size_bytes());
        frame.instant_offset += data.size_bytes();
        frame.instant_offset = 256u * (((frame.instant_offset) + 255u) / 256u);
    }
}

inline void TransferQueue::m_schedule_job(Job job) {
    {
        std::lock_guard<std::mutex> lock{m_worker_data->mutex};
        m_jobs.push_back(job);
    }
    m_worker_data->cv.notify_one();
}

inline void TransferQueue::m_run_worker(std::stop_token stop_token) {
    while (!stop_token.stop_requested()) {
        Job job;
        {
            std::unique_lock<std::mutex> lock{m_worker_data->mutex};
            m_worker_data->cv.wait(lock, [&] {
                return stop_token.stop_requested() || !m_jobs.empty();
            });
            if (stop_token.stop_requested()) {
                return;
            }
            job = std::move(m_jobs.front());
            m_jobs.pop_front();
        }
        auto wait_info = vk::SemaphoreWaitInfo{}
                             .setSemaphores(m_timeline_semaphore)
                             .setValues(job.wait_value);
        check_result(m_device.waitSemaphores(wait_info, UINT64_MAX),
                     std::source_location::current(), true);
        job.job();
        auto signal_info = vk::SemaphoreSignalInfo{}
                               .setSemaphore(m_timeline_semaphore)
                               .setValue(job.wait_value + 1);
        m_device.signalSemaphore(signal_info);
    }
}

inline vk::CommandBuffer TransferQueue::m_get_cmd(const Device& device) {
    auto& frame = m_transfer_frames[m_flight_index];
    vk::CommandBuffer cmd;
    if (!frame.free_cmds.empty()) {
        cmd = frame.free_cmds.back();
        frame.free_cmds.pop_back();
    } else {
        auto alloc_info = vk::CommandBufferAllocateInfo{}
                              .setCommandPool(frame.cmd_pool)
                              .setLevel(vk::CommandBufferLevel::ePrimary)
                              .setCommandBufferCount(5);
        frame.free_cmds.append_range(
            device.device().allocateCommandBuffers(alloc_info));
        cmd = frame.free_cmds.back();
        frame.free_cmds.pop_back();
    }
    frame.used_cmds.push_back(cmd);
    return cmd;
}

inline void TransferQueue::transfer_image(const Device& device,
                                          std::span<uint8_t> data, Image& dst,
                                          vk::ImageLayout src_layout,
                                          vk::ImageLayout dst_layout) {
    auto& frame = m_transfer_frames[m_flight_index];
    auto instant_staging_size_needed = data.size_bytes() + frame.instant_offset;
    m_resize_instant_buffer(device, instant_staging_size_needed);
    vmaCopyMemoryToAllocation(device.allocator(), data.data(),
                              frame.instant_buffer.m_allocation,
                              frame.instant_offset, data.size_bytes());

    auto cmd = m_get_cmd(device);
    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
    cmd.begin(begin_info);
    auto image_range = dst.subresource_range();
    auto image_barrier =
        vk::ImageMemoryBarrier2{}
            .setSrcStageMask({})
            .setSrcAccessMask({})
            .setDstStageMask(vk::PipelineStageFlagBits2::eAllTransfer)
            .setDstAccessMask(vk::AccessFlagBits2::eTransferWrite)
            .setOldLayout(src_layout)
            .setNewLayout(vk::ImageLayout::eTransferDstOptimal)
            .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setImage(dst.image())
            .setSubresourceRange(image_range);
    auto dependency_info =
        vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier);
    cmd.pipelineBarrier2(dependency_info);

    auto region = vk::BufferImageCopy{}
                      .setBufferOffset(frame.instant_offset)
                      .setImageSubresource(
                          vk::ImageSubresourceLayers{}
                              .setAspectMask(image_range.aspectMask)
                              .setBaseArrayLayer(image_range.baseArrayLayer)
                              .setLayerCount(image_range.layerCount)
                              .setMipLevel(0))
                      .setImageExtent(vk::Extent3D{dst.extent().width,
                                                   dst.extent().height, 1});
    cmd.copyBufferToImage(frame.instant_buffer.m_buffer, dst.image(),
                          vk::ImageLayout::eTransferDstOptimal, region);
    auto image_barrier_after =
        vk::ImageMemoryBarrier2{}
            .setSrcStageMask(vk::PipelineStageFlagBits2::eAllTransfer)
            .setSrcAccessMask(vk::AccessFlagBits2::eTransferWrite)
            .setDstStageMask({})
            .setDstAccessMask({})
            .setOldLayout(vk::ImageLayout::eTransferDstOptimal)
            .setNewLayout(dst_layout)
            .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setImage(dst.image())
            .setSubresourceRange(image_range);
    auto dependency_info_after =
        vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier_after);
    cmd.pipelineBarrier2(dependency_info_after);

    cmd.end();
    frame.instant_offset += data.size_bytes();
    frame.instant_offset = 256u * (((frame.instant_offset) + 255u) / 256u);
    // Unfortunate, but necessary as the image could be in use. Change to wait
    // timeline in the future, maybe
    device.device().waitIdle();
    auto cmd_submit_info = vk::CommandBufferSubmitInfo{}.setCommandBuffer(cmd);
    auto submit_info = vk::SubmitInfo2{}.setCommandBufferInfos(cmd_submit_info);
    m_queue.submit2(submit_info, frame.instant_fence);
    check_result(
        device.device().waitForFences(frame.instant_fence, true, UINT64_MAX),
        std::source_location::current(), true);
    device.device().resetFences(frame.instant_fence);
}

inline void TransferQueue::begin_frame(uint64_t flight_index) {
    m_flight_index = flight_index;
    auto& frame = m_transfer_frames[m_flight_index];
    // Renderer FiF being waited on guarantee these are safe to reuse
    frame.instant_offset = 0;
    frame.offset_bytes = 0;
    m_device.resetCommandPool(frame.cmd_pool);
}

inline void TransferQueue::destroy(const Device& device) {
    m_worker_data->worker.request_stop();
    m_worker_data->cv.notify_all();
    if (m_worker_data->worker.joinable()) {
        m_worker_data->worker.join();
    }
    for (auto& frame : m_transfer_frames) {
        frame.instant_buffer.destroy(device);
        frame.staging_buffer.destroy(device);
        device.device().destroyFence(frame.instant_fence);
        device.device().destroyCommandPool(frame.cmd_pool);
    }
    device.device().destroySemaphore(m_timeline_semaphore);
}

inline void TransferQueue::m_resize_instant_buffer(const Device& device,
                                                   uint64_t size_needed) {
    auto& frame = m_transfer_frames[m_flight_index];
    if (frame.instant_buffer.m_allocation_info.size < size_needed) {
        auto new_staging_buffer = Buffer<uint8_t>::build_unmanaged(
            BufferDesc{.device = device,
                       .initial_size = size_needed + (size_needed / 2),
                       .type = BufferType::eStaging});
        auto cmd = m_get_cmd(device);
        auto buffer_copy =
            vk::BufferCopy2{}.setSrcOffset(0).setDstOffset(0).setSize(
                frame.instant_buffer.allocation_size());
        auto copy_buffer = vk::CopyBufferInfo2{}
                               .setSrcBuffer(frame.instant_buffer.m_buffer)
                               .setDstBuffer(new_staging_buffer.buffer())
                               .setRegions(buffer_copy);
        auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
            vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
        // Unavoidable blocking submit, as instant buffers needs to grow
        // now.
        cmd.begin(begin_info);
        cmd.copyBuffer2(copy_buffer);
        cmd.end();
        auto cmd_submit_info =
            vk::CommandBufferSubmitInfo{}.setCommandBuffer(cmd);
        auto submit_info =
            vk::SubmitInfo2{}.setCommandBufferInfos(cmd_submit_info);
        m_queue.submit2(submit_info, frame.instant_fence);
        check_result(device.device().waitForFences(frame.instant_fence, true,
                                                   UINT64_MAX),
                     std::source_location::current(), true);
        device.device().resetFences(frame.instant_fence);
        frame.instant_buffer.destroy(device);
        frame.instant_buffer = std::move(new_staging_buffer);
    }
}

inline void TransferQueue::wait_idle(const Device& device) const {
    auto wait_info = vk::SemaphoreWaitInfo{}
                         .setSemaphores(m_timeline_semaphore)
                         .setValues(m_semaphore_target);
    check_result(device.device().waitSemaphores(wait_info, UINT32_MAX),
                 std::source_location::current(), true);
}

} // namespace effect::api::vulkan

#endif
