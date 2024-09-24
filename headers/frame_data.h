#ifndef EFFECT_FRAME_DATA_H
#define EFFECT_FRAME_DATA_H

#include "descriptors.h"
#include <functional>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {

// THIS WHOLE THING IS TEMPORARY
struct DeletionQueue {
    std::deque<std::function<void()>> deletors{};

    void push_function(std::function<void()> &&function) {
        deletors.push_back(function);
    }

    void flush() {
        // reverse iterate the deletion queue to execute all the functions
        for (auto it = deletors.rbegin(); it != deletors.rend(); it++) {
            (*it)(); // call functors
        }

        deletors.clear();
    }
};

struct FrameData {
    vk::CommandPool command_pool;
    vk::CommandBuffer command_buffer;
    vk::Semaphore swapchain_semaphore;
    vk::Fence render_fence;
    vk::Semaphore render_semaphore;
    DeletionQueue deletion_queue{};
    DescriptorAllocatorGrowable frame_descriptors;
};

class FrameDataBuilder {
  public:
    FrameDataBuilder &set_device(vk::Device device);
    FrameDataBuilder &set_buffer_count(uint32_t buffer_count);
    FrameDataBuilder &set_queue_family_index(uint32_t queue_family_index);
    FrameDataBuilder &set_command_pool_flags(vk::CommandPoolCreateFlags flags);
    FrameDataBuilder &set_fence_flags(vk::FenceCreateFlags flags);
    FrameDataBuilder &set_semaphore_flags(vk::SemaphoreCreateFlags flags);

    FrameData build();

    uint32_t queue_family_index{};
    uint32_t buffer_count{1};
    vk::CommandPoolCreateFlags command_pool_flags{};
    vk::Device device{nullptr};
    vk::FenceCreateFlags fence_flags{vk::FenceCreateFlagBits::eSignaled};
    vk::SemaphoreCreateFlags semaphore_flags{};
};

} // namespace effect

#endif
