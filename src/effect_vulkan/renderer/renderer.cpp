#include "effect_vulkan/renderer/renderer.h"

using namespace effect::api::vulkan;

void Renderer::idle() { m_device.device().waitIdle(); }

std::pair<Instance&&, vk::SurfaceKHR> Renderer::destroy() {
    m_pipeline.destroy(m_device);
    for (auto& frame : m_frames) {
        frame.destroy(m_device);
    }
    auto surface = m_swapchain.surface();
    m_swapchain.destroy(m_device);
    m_device.destroy();
    return {std::move(m_instance), surface};
}
