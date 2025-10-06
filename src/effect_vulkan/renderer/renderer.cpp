#include "effect_vulkan/renderer/renderer.h"

using namespace effect::api::vulkan;

void Renderer::idle() { m_device.device().waitIdle(); }

void Renderer::destroy() {
    for (auto& frame : m_frames) {
        frame.destroy(m_device);
    }
    m_swapchain.destroy(m_device);
    m_device.destroy();
}
