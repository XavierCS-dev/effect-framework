#ifndef EFFECT_VULKAN_QUEUE_H
#define EFFECT_VULKAN_QUEUE_H

#include "effect_vulkan/queue/queue_descriptors.h"
#include "effect_vulkan/renderpass/renderpass.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

// threadpools for rebar host visible copies etc can come later
class Queue {
  public:
    void write_buffer();
    void write_texture();
    RenderPass create_renderpass();
    void consume_renderpass();
    void submit();

  private:
    vk::CommandPool m_cmd_pool{};
    std::vector<vk::CommandBuffer> m_cmd_buffers{};
    std::vector<vk::CommandBuffer> m_staged_cmd_buffers{};
    std::vector<vk::CommandBuffer> m_submitted_cmd_buffers{};
    vk::Semaphore m_timeline_semaphore{};
};

} // namespace effect::api::vulkan

#endif
