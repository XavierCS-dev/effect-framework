#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/util/util.hpp"
#include <cstdint>
#include <effect_vulkan/transfer/transfer_queue.hpp>
#include <source_location>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::renderer::vulkan;

void Frame::wait_and_reset(const Device& device) {
    auto semaphore_wait_info = vk::SemaphoreWaitInfo{}
                                   .setSemaphores(m_timeline_semaphore)
                                   .setValues(m_semaphore_target);
    check_result(
        device.device().waitSemaphores(&semaphore_wait_info, UINT64_MAX),
        std::source_location::current(), true);
    device.device().resetCommandPool(m_pool);
}

uint64_t Frame::increment_semaphore() { return ++m_semaphore_target; }

void Frame::destroy(const Device& device) {
    auto vk_device = device.device();
    vk_device.freeCommandBuffers(m_pool, m_command_buffer);
    vk_device.destroyCommandPool(m_pool);
    vk_device.destroySemaphore(m_timeline_semaphore);
}
