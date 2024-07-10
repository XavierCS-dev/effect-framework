#ifndef EFFECT_FRAME_DATA_H
#define EFFECT_FRAME_DATA_H

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {

struct FrameData {
    vk::CommandPool command_pool;
    vk::CommandBuffer command_buffer;
};

class FrameDataBuilder {
  public:
    FrameDataBuilder &set_device(vk::Device device);
    FrameDataBuilder &set_buffer_count(uint32_t buffer_count);
    FrameDataBuilder &set_queue_family_index(uint32_t queue_family_index);
    FrameDataBuilder &set_flags(vk::CommandPoolCreateFlags flags);

    FrameData build();

  private:
    uint32_t queue_family_index{};
    uint32_t buffer_count{1};
    vk::CommandPoolCreateFlags flags{};
    vk::Device device{nullptr};
};

} // namespace effect

#endif
