#ifndef EFFECT_COMMON_DEBUG_UI_HPP
#define EFFECT_COMMON_DEBUG_UI_HPP

#include "glm/ext/vector_float3.hpp"
#include "imgui_impl_sdl3.h"
#include "vulkan/vulkan.hpp"

namespace effect::renderer {

class Renderer;

struct DebugInfo {
    uint32_t fps{};
    glm::vec3 world_position{};
    uint32_t node_count{};
    uint32_t instance_count{};
    uint64_t instance_buffer_size{};
};

struct DebugUIDesc {
    vk::Instance instance;
    vk::PhysicalDevice physical_device;
    vk::Device device;
    uint32_t queue_family;
    vk::Queue queue;
    SDL_Window* window;
    vk::Format target_format;
    vk::Format depth_format;
};

class DebugUI {
  public:
    DebugUI(vk::DescriptorPool pool) : m_descriptor_pool{pool} {}

    static DebugUI build(const DebugUIDesc& desc);

    void process_event(const SDL_Event& event);
    void begin_render_frame(DebugInfo& debug_info);

    void render(vk::CommandBuffer cmd) const;

    void destroy();

  private:
    friend Renderer;
    vk::DescriptorPool m_descriptor_pool;
};

} // namespace effect::renderer

#endif
