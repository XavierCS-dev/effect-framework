#ifndef EFFECT_VULKAN_RENDERPASS_H
#define EFFECT_VULKAN_RENDERPASS_H

#include "effect_vulkan/swapchain/render_attachment.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class Queue;

class RenderPass {
  public:
    RenderPass(vk::CommandBuffer cmd, vk::Image image)
        : m_cmd{cmd}, m_image{image} {}
    void set_render_attachment(RenderAttachment render_attachment);
    void set_scissor();
    void set_viewport();
    void bind_descripttors();
    void bind_vertex_buffer();
    void bind_index_buffer();
    void draw_indexed();
    void push_constants();
    void bind_pipeline();

  private:
    friend effect::api::vulkan::Queue;
    vk::CommandBuffer m_cmd{};
    vk::Image m_image{};
};

} // namespace effect::api::vulkan

#endif
