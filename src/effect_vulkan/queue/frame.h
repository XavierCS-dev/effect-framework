#ifndef EFFECT_VULKAN_FRAME_H
#define EFFECT_VULKAN_FRAME_H

#include "effect/util/util_macros.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {

class Frame {
  public:
    Frame(vk::CommandPool pool, vk::Device device,
          std::vector<vk::CommandBuffer> buffers,
          vk::Semaphore timeline_semaphore)
        : m_pool{pool}, m_device{device}, m_free_cmds{buffers},
          m_timeline_semaphore{timeline_semaphore} {}

    GETTER_PRIVATE(recorded_cmds)
    GETTER_PRIVATE(current_cmd_buffer) GETTER_PRIVATE(timeline_semaphore)
        GETTER_PRIVATE(semaphore_target) vk::CommandBuffer begin_recording();
    void end_recording();
    void reset();
    uint64_t increment_semaphore();
    void destroy();

  private:
    vk::CommandPool m_pool{};
    vk::Device m_device{};
    std::vector<vk::CommandBuffer> m_free_cmds{};
    std::vector<vk::CommandBuffer> m_recorded_cmds{};
    vk::CommandBuffer m_current_cmd_buffer{};
    vk::Semaphore m_timeline_semaphore{};
    uint64_t m_semaphore_target{0};
};

} // namespace effect::api::vulkan

#endif
