#include "effect_vulkan/queue/queue.h"
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect::api::vulkan;

void Queue::destroy() {
    auto wait_info = vk::SemaphoreWaitInfo{}
                         .setSemaphores(m_timeline_semaphore)
                         .setValues(m_semaphore_target);
    auto wait_res = m_device.waitSemaphores(&wait_info, 999999999);
    if (wait_res != vk::Result::eSuccess) {
        std::println("EFFECT VULKAN: {}", vk::to_string(wait_res));
    }
    m_device.destroyCommandPool(m_cmd_pool);
    m_device.destroySemaphore(m_timeline_semaphore);
}
