#include "effect_vulkan/queue/frame.h"
#include "effect_vulkan/queue/frame_builder.h"
#include <print>

using namespace effect::api::vulkan;

Frame FrameBuilder::build(const Device& device, const Queue& queue) {
    auto pool_info =
        vk::CommandPoolCreateInfo{}.setQueueFamilyIndex(queue.queue_family());

    auto pool = device.device().createCommandPool(pool_info);
    auto cmd_info = vk::CommandBufferAllocateInfo{}
                        .setCommandBufferCount(1)
                        .setCommandPool(pool)
                        .setLevel(vk::CommandBufferLevel::ePrimary);
    vk::CommandBuffer cmd_buffer =
        device.device().allocateCommandBuffers(cmd_info).front();
    auto semapore_type_info =
        vk::SemaphoreTypeCreateInfo{}
            .setSemaphoreType(vk::SemaphoreType::eTimeline)
            .setInitialValue(0);
    auto semaphore_info =
        vk::SemaphoreCreateInfo{}.setPNext(&semapore_type_info);
    auto timeline_semaphore = device.device().createSemaphore(semaphore_info);
    return Frame{pool, cmd_buffer, timeline_semaphore};
}
