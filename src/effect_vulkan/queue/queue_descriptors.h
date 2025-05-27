#ifndef EFFECT_VULKAN_QUEUE_DESCRIPTORS_H
#define EFFECT_VULKAN_QUEUE_DESCRIPTORS_H

#include <functional>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

struct QueueSubmit {
    std::function<void()> start_function{};
    vk::CommandBuffer cmd_buffer{};
    std::function<void()> end_function{};
};

} // namespace effect::api::vulkan

#endif
