#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/common.h"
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

vk::CommandBuffer TransferQueue::m_get_cmd(const Device& device) {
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
    m_used_cmds.push_back(cmd);
    return cmd;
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
    return new_buffer;
}

template <typename T>
void TransferQueue::transfer_copy_less(const Device& device, std::span<T> data,
                                       UnmanagedBuffer<T>& dst,
                                       uint64_t dst_offset) {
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
            staging_buffer = resize_buffer(device, staging_buffer,
                                           buffer_offset + data.size_bytes());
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
        if (frame.instant_buffer.m_allocation_info.size <
            instant_staging_size_needed) {
            auto new_staging_buffer =
                BufferBuilder<uint8_t>{}
                    .set_buffer_type(BufferType::eStaging)
                    .set_initial_size(instant_staging_size_needed +
                                      (instant_staging_size_needed / 2))
                    .build_unmanaged(device);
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
            check_result(device.device().waitForFences(frame.instant_fence,
                                                       true, UINT64_MAX),
                         std::source_location::current(), true);
            device.device().resetFences(frame.instant_fence);
            frame.instant_buffer.destroy(device);
            frame.instant_buffer = std::move(new_staging_buffer);
        }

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

void TransferQueue::transfer_image(const Device& device,
                                   std::span<uint8_t> data, Image& dst,
                                   vk::ImageLayout src_layout,
                                   vk::ImageLayout dst_layout) {
    auto& frame = m_transfer_frames[m_flight_index];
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

void TransferQueue::begin_frame(uint64_t flight_index) {
    m_flight_index = flight_index;
    auto& frame = m_transfer_frames[m_flight_index];
    // Renderer FiF being waited on guarantee these buffers are safe to reuse
    frame.instant_offset = 0;
    frame.offset_bytes = 0;
}

void TransferQueue::destroy(const Device& device) {
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_worker_running = false;
    }
    m_cv.notify_all();
    if (m_worker.joinable()) {
        m_worker.join();
    }

    m_device.destroyCommandPool(m_cmd_pool);
    for (auto& frame : m_transfer_frames) {
        frame.instant_buffer.destroy(device);
        frame.staging_buffer.destroy(device);
        device.device().destroyFence(frame.instant_fence);
    }
    device.device().destroySemaphore(m_timeline_semaphore);
}
