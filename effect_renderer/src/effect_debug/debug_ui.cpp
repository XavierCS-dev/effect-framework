#include "effect_vulkan/device/device.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_vulkan.h"
#include "vulkan/vulkan.hpp"
#include <effect_renderer/debug/debug_ui.hpp>

using namespace effect::renderer;

void DebugUI::process_event(const SDL_Event* event) {
    ImGui_ImplSDL3_ProcessEvent(event);
}

void DebugUI::begin_render_frame() {
    ImGui_ImplVulkan_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    ImGui::ShowDemoWindow();
}

void DebugUI::render(vk::CommandBuffer cmd) const {
    ImGui::Render();
    ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), cmd);
}

void DebugUI::destroy(const api::vulkan::Device& device) {
    ImGui_ImplVulkan_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
    device.device().destroyDescriptorPool(m_descriptor_pool);
}
