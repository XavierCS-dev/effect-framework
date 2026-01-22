#include "effect_vulkan/device/device.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_vulkan.h"
#include "vulkan/vulkan.hpp"
#include <effect_renderer/debug/debug_ui.hpp>

using namespace effect::renderer;

void DebugUI::process_event(const SDL_Event& event) {
    ImGui_ImplSDL3_ProcessEvent(&event);
}

void DebugUI::begin_render_frame(DebugInfo& info) {
    ImGui_ImplVulkan_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    ImGui::Text("FPS %d\nPosition x: %f, y: %f, z: %f\nNode Count %d\nInstance "
                "count %d\nEnd of Instance Buffer (bytes) %ld\nEnd of Instance "
                "Buffer (Elements) %ld\nInstance Buffer allocation size %ld",
                info.fps, info.world_position.x, info.world_position.y,
                info.world_position.z, info.node_count, info.instance_count,
                info.instance_buffer_bytes, info.instance_buffer_end,
                info.instance_buffer_size);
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
