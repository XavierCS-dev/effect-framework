#ifndef EFFECT_VULKAN_FRAME_H
#define EFFECT_VULKAN_FRAME_H

#include "effect/util/util_macros.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {

class Frame {
  public:
    Frame(vk::CommandPool pool, vk::CommandBuffer buffer,
          vk::Semaphore timeline_semaphore)
        : m_pool{pool}, m_command_buffer{buffer},
          m_timeline_semaphore{timeline_semaphore} {}

    GETTER_PRIVATE(command_buffer)
    GETTER_PRIVATE(timeline_semaphore)
    GETTER_PRIVATE(semaphore_target)
    vk::CommandBuffer get_cmd();
    void reset();
    uint64_t increment_semaphore();
    void destroy();

  private:
    vk::CommandPool m_pool{};
    vk::CommandBuffer m_command_buffer{};
    vk::Semaphore m_timeline_semaphore{};
    vk::Semaphore m_acquire_semaphore{};
    vk::Semaphore m_render_semaphore{};
    uint64_t m_semaphore_target{0};
};

} // namespace effect::api::vulkan

#endif
