#ifndef EFFECT_RENDERER_DEBUG_UI_HPP
#define EFFECT_RENDERER_DEBUG_UI_HPP

#include "effect_vulkan/device/device.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_vulkan.h"
#include "vulkan/vulkan.hpp"

namespace effect::renderer {

class DebugUI {
  public:
    DebugUI(vk::DescriptorPool pool) : m_descriptor_pool{pool} {}

    void process_event(const SDL_Event* event);
    void begin_render_frame();

    void render(vk::CommandBuffer cmd);

    void destroy(const api::vulkan::Device& device);

  private:
    vk::DescriptorPool m_descriptor_pool;
};

} // namespace effect::renderer

#endif
