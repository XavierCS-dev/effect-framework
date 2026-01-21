#ifndef EFFECT_RENDERER_DEBUG_UI_HPP
#define EFFECT_RENDERER_DEBUG_UI_HPP

#include "effect_vulkan/device/device.h"
#include "glm/ext/vector_float3.hpp"
#include "imgui_impl_sdl3.h"
#include "vulkan/vulkan.hpp"

namespace effect::renderer {

struct DebugInfo {
    uint32_t fps{};
    glm::vec3 world_position{};
    uint32_t node_count{};
    uint32_t instance_count{};
    uint64_t instance_buffer_bytes{};
    uint64_t instance_buffer_end{};
    uint64_t instance_buffer_size{};
};

class DebugUI {
  public:
    DebugUI(vk::DescriptorPool pool) : m_descriptor_pool{pool} {}

    void process_event(const SDL_Event* event);
    void begin_render_frame(DebugInfo& debug_info);

    void render(vk::CommandBuffer cmd) const;

    void destroy(const api::vulkan::Device& device);

  private:
    vk::DescriptorPool m_descriptor_pool;
};

} // namespace effect::renderer

#endif
