#include "effect_vulkan/frame/frame.h"
#include "effect_vulkan/frame/frame_builder.h"
#include <cstdlib>
#include <exception>
#include <print>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_handles.hpp>

using namespace effect::api::vulkan;

Frame FrameBuilder::build(const Device& device, const Queue& queue) {
    vk::CommandPool pool{};
    vk::CommandBuffer cmd_buffer{};
    vk::Semaphore timeline_semaphore{};
    auto vk_device = device.device();
    try {
        auto pool_info = vk::CommandPoolCreateInfo{}.setQueueFamilyIndex(
            queue.queue_family());
        pool = vk_device.createCommandPool(pool_info);
        auto cmd_info = vk::CommandBufferAllocateInfo{}
                            .setCommandBufferCount(1)
                            .setCommandPool(pool)
                            .setLevel(vk::CommandBufferLevel::ePrimary);
        cmd_buffer = vk_device.allocateCommandBuffers(cmd_info).front();
        auto semapore_type_info =
            vk::SemaphoreTypeCreateInfo{}
                .setSemaphoreType(vk::SemaphoreType::eTimeline)
                .setInitialValue(0);
        auto semaphore_info =
            vk::SemaphoreCreateInfo{}.setPNext(&semapore_type_info);
        timeline_semaphore = vk_device.createSemaphore(semaphore_info);
    } catch (const std::exception& e) {
        std::println("EFFECT_VULKAN failed to create frame!: {}", e.what());
        std::abort();
    }
    return Frame{pool, cmd_buffer, timeline_semaphore};
}
