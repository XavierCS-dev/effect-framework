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
#include <stop_token>
#include <utility>

using namespace effect::api::vulkan;

void TransferQueue::m_schedule_job(Job job) {
    {
        std::lock_guard<std::mutex> lock{m_mutex};
        m_jobs.push_back(job);
    }
    m_cv.notify_one();
}

void TransferQueue::m_run_worker(std::stop_token stop_token) {
    while (!stop_token.stop_requested()) {
        Job job;
        {
            std::unique_lock<std::mutex> lock{m_mutex};
            m_cv.wait(lock, [&] {
                return !stop_token.stop_requested() || !m_jobs.empty();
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
    // TODO: Need to reset command buffers! Maybe they need to be per FiF
}

void TransferQueue::destroy(const Device& device) {
    m_worker.request_stop();
    m_cv.notify_all();
    m_device.destroyCommandPool(m_cmd_pool);
    for (auto& frame : m_transfer_frames) {
        frame.instant_buffer.destroy(device);
        frame.staging_buffer.destroy(device);
        device.device().destroyFence(frame.instant_fence);
    }
    device.device().destroySemaphore(m_timeline_semaphore);
}
