#include "effect_vulkan/device/device.h"
#include "effect/swapchain/swapchain_desc.h"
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
                     "to create second swapchain! Aborting");
        std::abort();
    }
    return SwapchainBuilder{}
        .set_desc(desc)
        .set_surface(m_surface.value())
        .build(m_device, m_physical_device);
}
