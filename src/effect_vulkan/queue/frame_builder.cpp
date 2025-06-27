#include "effect_vulkan/queue/frame_builder.h"
#include <print>

using namespace effect::api::vulkan;

Frame FrameBuilder::build(vk::Device device) {
    auto pool_info =
        vk::CommandPoolCreateInfo{}.setQueueFamilyIndex(desc.queue_family);
    vk::CommandPool pool;
    try {
        pool = device.createCommandPool(pool_info);
    } catch (vk::Result error) {
        std::println("EFFECT VULKAN (QueueBuilder::build): Failed to create "
                     "command pool: {}",
                     vk::to_string(error));
        std::abort();
    }

    auto buffer_info = vk::CommandBufferAllocateInfo{}
                           .setCommandPool(pool)
                           .setLevel(vk::CommandBufferLevel::ePrimary)
                           .setCommandBufferCount(1);
    std::vector<vk::CommandBuffer> cmd_buffers;
    try {
        cmd_buffers = device.allocateCommandBuffers(buffer_info);
    } catch (vk::Result error) {
        std::println("EFFECT VULKAN (QueueBuilder::build): Failed to allocate "
                     "command buffers, {}",
                     vk::to_string(error));
    }

    auto semaphore_type_info =
        vk::SemaphoreTypeCreateInfo{}.setInitialValue(0).setSemaphoreType(
            vk::SemaphoreType::eTimeline);
    auto semaphore_info =
        vk::SemaphoreCreateInfo{}.setPNext(&semaphore_type_info);
    vk::Semaphore timeline_semaphore;
    try {
        timeline_semaphore = device.createSemaphore(semaphore_info);
    } catch (vk::Result error) {
        std::println("Effect Vulkan (QueueBuilder::build): Failed to create "
                     "timeline semaphore: {}",
                     vk::to_string(error));
        std::abort();
    }
    return Frame{pool, device, cmd_buffers[0], timeline_semaphore};
}
