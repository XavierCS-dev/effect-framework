#include "effect_vulkan/device/device.h"
#include "effect/descriptors/queue_descriptors.h"
#include "effect/descriptors/swapchain_descriptors.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/queue/queue_builder.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include "effect_vulkan/swapchain/swapchain_builder.h"
#include <print>

using namespace effect::api::vulkan;

void Device::destroy() {
    vmaDestroyAllocator(m_allocator);
    m_device.destroy();
}

Swapchain Device::create_swapchain(effect::SwapchainDesc desc) {
    if (!m_surface.has_value()) {
        std::println("effect::api::vulkan::Device::create_swapchain(): Tried "
                     "to create swapchain without a surface! Aborting");
        std::abort();
    }
    if (!m_queue.has_value()) {
        std::println("effect::api::vulkan::Device::create_swapchain(): Tried "
                     "to create a swapchain without a queue! Aborting");
        std::abort();
    }
    return SwapchainBuilder{}
        .set_desc(desc)
        .set_surface(m_surface.value())
        .build(m_device, m_physical_device, m_queue.value());
}

Queue Device::create_queue(effect::QueueDesc desc) {
    auto queue = QueueBuilder{}.set_desc(desc).build(m_device, m_vkb_device);
    m_queue = queue.queue();
    return queue;
}
