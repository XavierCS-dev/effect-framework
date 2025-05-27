#ifndef EFFECT_VULKAN_QUEUE_H
#define EFFECT_VULKAN_QUEUE_H

#include "effect_vulkan/queue/queue_descriptors.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

class Queue {
  public:
    void write_buffer();
    void write_texture();
    void write_renderpass();
    void submit();

  private:
    vk::CommandPool m_cmd_pool{};
    std::vector<vk::CommandBuffer> m_cmd_buffers{};
    std::vector<QueueSubmit> submits{};
    vk::Semaphore m_timeline_semaphore{};
};

} // namespace effect::api::vulkan

#endif
