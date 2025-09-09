#ifndef EFFECT_VULKAN_RENDERPASS_H
#define EFFECT_VULKAN_RENDERPASS_H

#include "effect/descriptors/descriptors.h"
#include "effect/descriptors/pipeline_descriptors.h"
#include "effect/primitives/dimensions.h"
#include "effect_vulkan/image/render_attachment.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class Queue;

template <typename T> class RenderPass {
  public:
    RenderPass(vk::CommandBuffer cmd, Rect2D render_area, T render_attachment)
        : m_cmd{cmd}, m_render_area{render_area},
          m_render_attachment{render_attachment} {}

    void begin();
    void set_scissor(effect::Rect2D scissor);
    void set_viewport(effect::Viewport viewport);
    void bind_input_attachments(std::vector<RenderAttachment> attachments);
    void bind_vertex_buffer();
    void bind_index_buffer();
    void draw_indexed();
    void draw(uint32_t vertex_count, uint32_t instance_count,
              uint32_t first_vertex, uint32_t first_instance);
    void push_constants();
    void bind_pipeline(Pipeline& pipeline, effect::PipelineBindPoint stage);

    // This should also null all references on top of ending rendering
    void end();

  private:
    friend effect::api::vulkan::Queue;
    void bind_descriptors(std::vector<vk::DescriptorSet>& descriptors,
                          vk::PipelineLayout layout);

    vk::PipelineLayout m_current_layout{};
    vk::CommandBuffer m_cmd{};
    Rect2D m_render_area{};
    T m_render_attachment;
};

} // namespace effect::api::vulkan

#endif
