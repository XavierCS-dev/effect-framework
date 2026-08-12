#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_core.h>

using namespace effect::renderer::vulkan;

void TransferQueue::copy_buffers(const Device& device, UnmanagedBuffer& src,
                                 UnmanagedBuffer& dst, size_t src_offset_bytes,
                                 size_t dst_offset_bytes, size_t size_bytes) {
    copy_vk_buffers(device, src.buffer(), dst.buffer(), src_offset_bytes,
                    dst_offset_bytes, size_bytes);
}

void TransferQueue::copy_vk_buffers(const Device& device, vk::Buffer src,
                                    vk::Buffer dst, size_t src_offset_bytes,
                                    size_t dst_offset_bytes,
                                    size_t size_bytes) {
    auto semaphore_target = m_semaphore_target;
    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
    vk::CommandBuffer cmd = m_get_cmd(device);
    cmd.begin(begin_info);
    auto region = vk::BufferCopy2{}
                      .setSrcOffset(src_offset_bytes)
                      .setDstOffset(dst_offset_bytes)
                      .setSize(size_bytes);
    auto buffer_copy =
        vk::CopyBufferInfo2{}.setSrcBuffer(src).setDstBuffer(dst).setRegions(
            region);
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

void TransferQueue::resize_buffer(const Device& device, UnmanagedBuffer& buffer,
                                  size_t length) {

    buffer.m_buffer_info.buffer_info.size = length * buffer.item_size();
    auto new_buffer =
        allocate_vk_buffer(device, buffer.name(), buffer.m_buffer_type,
                           buffer.m_buffer_info, buffer.item_size());

    auto length_bytes = length * buffer.item_size();
    auto size = length_bytes >= buffer.m_allocation_info.size
                    ? buffer.m_allocation_info.size
                    : length_bytes;
    copy_vk_buffers(device, buffer.buffer(), new_buffer.buffer, 0, 0, size);
    m_schedule_job(
        {[allocator = device.allocator(), old_allocation = buffer.m_allocation,
          old_buffer = buffer.m_buffer] mutable {
             vmaDestroyBuffer(allocator, old_buffer, old_allocation);
         },
         m_semaphore_target});
    m_next_target();
    buffer.m_allocation = new_buffer.allocation;
    buffer.m_allocation_info = new_buffer.allocation_info;
    buffer.m_buffer = new_buffer.buffer;
}

void TransferQueue::transfer_copy_less(const Device& device,
                                       std::span<const std::byte> data,
                                       UnmanagedBuffer& dst,
                                       uint64_t dst_offset_bytes) {
    auto wait = m_semaphore_target;
    if (dst.host_visible()) {
        auto job = [allocator = device.allocator(),
                    allocation = dst.m_allocation, data = data.data(),
                    offset = dst_offset_bytes, size = data.size_bytes()]() {
            vmaCopyMemoryToAllocation(allocator, data, allocation, offset,
                                      size);
        };
        m_schedule_job({.job = job, .wait_value = wait});
        m_next_target();
        return;
    } else {
        if (m_staging_buffer.m_allocation_info.size <
            data.size_bytes() + m_staging_offset) {
            resize_buffer(device, m_staging_buffer,
                          m_staging_offset + data.size_bytes());
        }
        auto job = [allocator = device.allocator(),
                    allocation = m_staging_buffer.m_allocation,
                    data = data.data(), offset = m_staging_offset,
                    size = data.size_bytes()]() {
            vmaCopyMemoryToAllocation(allocator, data, allocation, offset,
                                      size);
        };

        m_schedule_job({.job = job, .wait_value = m_semaphore_target});
        m_next_target();

        // buffer_offset is bytes, so no conversion required
        copy_buffers(device, m_staging_buffer, dst, m_staging_offset,
                     dst_offset_bytes, data.size_bytes());
        m_staging_offset += data.size_bytes();
        m_staging_offset = 256u * (((m_staging_offset) + 255u) / 256u);
    }
}

void TransferQueue::transfer(const Device& device,
                             std::span<const std::byte> data,
                             UnmanagedBuffer& dst, uint64_t dst_offset) {

    if (dst.host_visible()) {
        // Unfortunate, but necessary for data that is not per FiF. Per FiF
        // should be using copy less anyway.
        device.device().waitIdle();

        vmaCopyMemoryToAllocation(device.allocator(), data.data(),
                                  dst.m_allocation, dst_offset,
                                  data.size_bytes());
    } else {
        auto instant_staging_size_needed = data.size_bytes() + m_instant_offset;
        m_resize_instant_buffer(device, instant_staging_size_needed);
        vmaCopyMemoryToAllocation(device.allocator(), data.data(),
                                  m_instant_buffer.m_allocation,
                                  m_instant_offset, data.size_bytes());
        // Unfortunate, but necessary for data that is not per FiF. Per FiF
        // should be using copy less anyway.
        device.device().waitIdle();
        copy_buffers(device, m_instant_buffer, dst, m_instant_offset,
                     dst_offset, data.size_bytes());
        m_instant_offset += data.size_bytes();
        m_instant_offset = 256u * (((m_instant_offset) + 255u) / 256u);
    }
}

void TransferQueue::m_schedule_job(Job job) {
    {
        std::lock_guard<std::mutex> lock{m_worker_data.mutex};
        m_jobs.push_back(job);
    }
    m_worker_data.cv.notify_one();
}

void TransferQueue::m_run_worker(std::stop_token stop_token) {
    while (!stop_token.stop_requested()) {
        Job job;
        {
            std::unique_lock<std::mutex> lock{m_worker_data.mutex};
            m_worker_data.cv.wait(lock, [&] {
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

vk::CommandBuffer TransferQueue::m_get_cmd(const Device& device) {
    vk::CommandBuffer cmd;
    if (!m_free_cmds.empty()) {
        cmd = m_free_cmds.back();
        m_free_cmds.pop_back();
    } else {
        auto alloc_info = vk::CommandBufferAllocateInfo{}
                              .setCommandPool(m_cmd_pool)
                              .setLevel(vk::CommandBufferLevel::ePrimary)
                              .setCommandBufferCount(5);
        m_free_cmds.append_range(
            device.device().allocateCommandBuffers(alloc_info));
        cmd = m_free_cmds.back();
        m_free_cmds.pop_back();
    }
    m_used_cmds.push_back(cmd);
    return cmd;
}

void TransferQueue::transfer_image(const Device& device,
                                   std::span<const std::byte> data, Image& dst,
                                   vk::ImageLayout src_layout,
                                   vk::ImageLayout dst_layout) {
    auto instant_staging_size_needed = data.size_bytes() + m_instant_offset;
    m_resize_instant_buffer(device, instant_staging_size_needed);
    vmaCopyMemoryToAllocation(device.allocator(), data.data(),
                              m_instant_buffer.m_allocation, m_instant_offset,
                              data.size_bytes());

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
                      .setBufferOffset(m_instant_offset)
                      .setImageSubresource(
                          vk::ImageSubresourceLayers{}
                              .setAspectMask(image_range.aspectMask)
                              .setBaseArrayLayer(image_range.baseArrayLayer)
                              .setLayerCount(image_range.layerCount)
                              .setMipLevel(0))
                      .setImageExtent(vk::Extent3D{dst.extent().width,
                                                   dst.extent().height, 1});
    cmd.copyBufferToImage(m_instant_buffer.m_buffer, dst.image(),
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
    m_instant_offset += data.size_bytes();
    m_instant_offset = 256u * (((m_instant_offset) + 255u) / 256u);
    // Unfortunate, but necessary as the image could be in use. Change to wait
    // timeline in the future, maybe
    device.device().waitIdle();
    auto cmd_submit_info = vk::CommandBufferSubmitInfo{}.setCommandBuffer(cmd);
    auto submit_info = vk::SubmitInfo2{}.setCommandBufferInfos(cmd_submit_info);
    m_queue.submit2(submit_info, m_instant_fence);
    check_result(
        device.device().waitForFences(m_instant_fence, true, UINT64_MAX),
        std::source_location::current(), true);
    device.device().resetFences(m_instant_fence);
}

void TransferQueue::begin_frame(uint64_t flight_index) {
    m_flight_index = flight_index;
    // Renderer FiF being waited on guarantee these are safe to reuse
    m_instant_offset = 0;
    m_staging_offset = 0;
    m_device.resetCommandPool(m_cmd_pool);
}

void TransferQueue::destroy(const Device& device) {
    m_worker_data.worker.request_stop();
    m_worker_data.cv.notify_all();
    if (m_worker_data.worker.joinable()) {
        m_worker_data.worker.join();
    }
    GPUResources::m_destroy_buffer(device, m_instant_buffer);
    GPUResources::m_destroy_buffer(device, m_staging_buffer);
    device.device().destroyFence(m_instant_fence);
    device.device().destroyCommandPool(m_cmd_pool);
    device.device().destroySemaphore(m_timeline_semaphore);
}

void TransferQueue::m_resize_instant_buffer(const Device& device,
                                            uint64_t size_needed) {
    if (m_instant_buffer.m_allocation_info.size < size_needed) {
        auto new_staging_buffer = GPUResources::m_create_buffer(
            device, BufferDesc{.name = "TransferQueue_InstantBuffer",
                               .initial_size = size_needed + (size_needed / 2),
                               .type = BufferType::eStaging,
                               .item_size = sizeof(std::byte)});
        auto cmd = m_get_cmd(device);
        auto buffer_copy =
            vk::BufferCopy2{}.setSrcOffset(0).setDstOffset(0).setSize(
                m_instant_buffer.allocation_size());
        auto copy_buffer = vk::CopyBufferInfo2{}
                               .setSrcBuffer(m_instant_buffer.m_buffer)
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
        m_queue.submit2(submit_info, m_instant_fence);
        check_result(
            device.device().waitForFences(m_instant_fence, true, UINT64_MAX),
            std::source_location::current(), true);
        device.device().resetFences(m_instant_fence);
        GPUResources::m_destroy_buffer(device, m_instant_buffer);
        m_instant_buffer = std::move(new_staging_buffer);
    }
}

void TransferQueue::wait_idle(const Device& device) const {
    auto wait_info = vk::SemaphoreWaitInfo{}
                         .setSemaphores(m_timeline_semaphore)
                         .setValues(m_semaphore_target);
    check_result(device.device().waitSemaphores(wait_info, UINT32_MAX),
                 std::source_location::current(), true);
}
