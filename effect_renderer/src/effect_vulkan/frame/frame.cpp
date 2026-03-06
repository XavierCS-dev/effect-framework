#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_vulkan/frame/frame.h"
#include "effect_vulkan/transfer/data_writer.h"
#include "effect_vulkan/util/util.h"
#include <cstdint>
#include <source_location>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void Frame::wait_and_reset(const Device& device) {
    auto semaphore_wait_info = vk::SemaphoreWaitInfo{}
                                   .setSemaphores(m_timeline_semaphore)
                                   .setValues(m_semaphore_target);
    api::vulkan::check_result(
        device.device().waitSemaphores(&semaphore_wait_info, UINT64_MAX),
        std::source_location::current(), true);
    device.device().resetCommandPool(m_pool);
    m_instance_buffer_offset = 0;
}

uint64_t Frame::increment_semaphore() { return ++m_semaphore_target; }

void Frame::write_uniform_data(const Device& device, TransferQueue& queue,
                               const renderer::UniformData& uniform_data) {
    m_uniform_data[0] = uniform_data;
    queue.transfer_copy_less<renderer::UniformData>(device, m_uniform_data,
                                                    m_uniform_buffer, 0);
}

void Frame::write_instance_data(
    const Device& device, TransferQueue& queue,
    std::span<renderer::RenderInstanceData> render_instance_data,
    std::span<RenderInstanceBlock> blocks) {
    auto size_needed = render_instance_data.size() + m_instance_buffer_offset;
    if (size_needed > (m_instance_buffer.allocation_size() /
                       sizeof(renderer::RenderInstanceData))) {
        m_instance_buffer = queue.resize_buffer(
            device, m_instance_buffer, size_needed + (size_needed / 2));
    }
    queue.transfer_copy_less(device, render_instance_data, m_instance_buffer,
                             m_instance_buffer_offset);
    m_instance_buffer_offset += render_instance_data.size();
    m_render_instance_blocks.append_range(blocks);
}

void Frame::destroy(const Device& device) {
    auto vk_device = device.device();
    vk_device.freeCommandBuffers(m_pool, m_command_buffer);
    vk_device.destroyCommandPool(m_pool);
    vk_device.destroySemaphore(m_timeline_semaphore);
    m_instance_buffer.destroy(device);
    m_uniform_buffer.destroy(device);
}
