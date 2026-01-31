#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/transfer/transfer_queue.h"
#include "effect_vulkan/util/util.h"
#include "vulkan/vulkan.hpp"
#include <cstdint>
#include <functional>
#include <mutex>
#include <source_location>
#include <span>

using namespace effect::api::vulkan;

void TransferQueue::m_schedule_job(Job job) {
    {
        std::lock_guard<std::mutex> lock{m_mutex};
        m_jobs.push_back(job);
    }
    m_cv.notify_one();
}

void TransferQueue::m_run_worker() {
    while (m_worker_running) {
        Job job;
        {
            std::unique_lock<std::mutex> lock{m_mutex};
            m_cv.wait(lock,
                      [&] { return !m_worker_running || !m_jobs.empty(); });
            if (!m_worker_running) {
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

template <typename T, typename U>
void TransferQueue::copy_buffers(const Device& device, UnmanagedBuffer<T>& src,
                                 UnmanagedBuffer<U>& dst,
                                 uint64_t src_offset_bytes,
                                 uint64_t dst_offset_bytes,
                                 uint64_t size_bytes) {
    auto semaphore_target = m_semaphore_target;
    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
    vk::CommandBuffer cmd;
    if (!m_free_cmds.empty()) {
        cmd = m_free_cmds.back();
        m_free_cmds.pop_back();
    } else {
        auto alloc_info =
            vk::CommandBufferAllocateInfo{}
                .setCommandPool(m_cmd_pool)
                .setLevel(vk::CommandBufferLevel::ePrimary)
                .setCommandBufferCount(
                    m_used_cmds.size()); // Should never be 0 in this branch, so
                                         // if it is, VL will alert me to a bug
        m_free_cmds.append_range(
            device.device().allocateCommandBuffers(alloc_info));
        cmd = m_free_cmds.back();
        m_free_cmds.pop_back();
    }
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
    m_used_cmds.push_back(cmd);
    // next target doesn't need to be called here as it was already called above
    // in setting the signal semaphore value
}

template <typename T>
UnmanagedBuffer<T> TransferQueue::resize_buffer(const Device& device,
                                                UnmanagedBuffer<T>& buffer,
                                                uint64_t length) {
    auto new_buffer = BufferBuilder<T>{}
                          .set_buffer_type(buffer.m_buffer_type)
                          .set_initial_size(length)
                          .build_unmanaged(device);
    auto length_bytes = length * sizeof(T);
    auto size = length_bytes >= buffer.m_allocation_info.size
                    ? buffer.m_allocation_info.size
                    : length_bytes;
    copy_buffers(device, buffer, new_buffer, 0, 0, size);
    m_schedule_job(
        {[&, old_buf = std::move(buffer)]() { old_buf.destroy(device); },
         m_semaphore_target});
    m_next_target();
}

template <typename T>
void TransferQueue::transfer(const Device& device, std::span<T> data,
                             UnmanagedBuffer<T>& dst, uint64_t dst_offset) {
    auto wait = m_semaphore_target;
    if (dst.host_visible()) {
        auto job = [&]() {
            vmaCopyMemoryToAllocation(device.allocator(), data.data(),
                                      dst.m_allocation, dst_offset,
                                      data.size_bytes());
        };
        m_schedule_job({.job = std::move(job), .wait_value = wait});
        m_next_target();
        return;
    } else {
        auto& frame = m_transfer_frames[m_flight_index];
        auto& staging_buffer = frame.staging_buffer;
        auto& buffer_offset = frame.offset_bytes;
        if (staging_buffer.m_allocation_info.size <
            data.size_bytes() + buffer_offset) {
            resize_buffer(device, staging_buffer,
                          staging_buffer.m_allocation_info.size +
                              buffer_offset);
        }
        auto job = [&]() {
            vmaCopyMemoryToAllocation(device.allocator(), data.data(),
                                      staging_buffer.m_allocation,
                                      buffer_offset, data.size_bytes());
        };

        m_schedule_job({.job = job, .wait_value = m_semaphore_target});
        m_next_target();

        // buffer_offset is bytes, so no conversion required
        copy_buffers(device, staging_buffer, dst, buffer_offset,
                     dst_offset * sizeof(T), data.size_bytes());
        buffer_offset += data.size_bytes();
    }
}
