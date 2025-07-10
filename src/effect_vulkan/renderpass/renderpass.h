#ifndef EFFECT_VULKAN_RENDERPASS_H
#define EFFECT_VULKAN_RENDERPASS_H

#include "effect/descriptors/descriptors.h"
#include "effect/descriptors/pipeline_descriptors.h"
#include "effect_vulkan/image/input_attachment.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class Queue;

class RenderPass {
  public:
    RenderPass(vk::CommandBuffer cmd, vk::Image image,
               RenderingAttachmentUsage attachment_usage)
        : m_cmd{cmd}, m_image{image}, m_attachment_usage{attachment_usage} {}
    void set_scissor(effect::Rect2D scissor);
    void set_viewport(effect::Viewport viewport);
    void set_input_attachments(std::vector<InputAttachment> attachments);
    void bind_vertex_buffer();
    void bind_index_buffer();
    void draw_indexed();
    void draw(uint32_t vertex_count, uint32_t instance_count,
              uint32_t first_vertex, uint32_t first_instance);
    void push_constants();
    void bind_pipeline(Pipeline& pipeline, effect::PipelineBindPoint stage);

  private:
    friend effect::api::vulkan::Queue;
    void bind_descriptors(std::vector<vk::DescriptorSet>& descriptors,
                          vk::PipelineLayout layout);

    vk::PipelineLayout m_current_layout{};
    vk::CommandBuffer m_cmd{};
    vk::Image m_image{};
    RenderingAttachmentUsage m_attachment_usage;
};

} // namespace effect::api::vulkan

#endif
