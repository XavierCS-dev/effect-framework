/* #include "VkBootstrap.h"
#include "effect/debug/logger.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/transfer/transfer_queue.h"
#include "effect_vulkan/transfer/transfer_queue_builder.h"
#include "effect_vulkan/util/util.h"
#include "vulkan/vulkan.hpp"
#include <cstdint>
#include <stdexcept>
#include <vulkan/vulkan_core.h>

using namespace effect::api::vulkan;

TransferQueue TransferQueueBuilder::build(const Device& device) {
    if (!queue_family && queue != nullptr) {
        effect::log_err("Queue family must be set if queue provided",
                        std::source_location::current(), true);
    }
    auto timeline_info = vk::SemaphoreTypeCreateInfo{}
                             .setSemaphoreType(vk::SemaphoreType::eTimeline)
                             .setInitialValue(0);
    auto semaphore_info = vk::SemaphoreCreateInfo{}.setPNext(&timeline_info);

    auto command_pool_info =
        vk::CommandPoolCreateInfo{}.setQueueFamilyIndex(*queue_family);

    vk::Semaphore semaphore;
    vk::CommandPool command_pool;
    vk::CommandBuffer command_buffer;
    try {
        semaphore = device.device().createSemaphore(semaphore_info);
        command_pool = device.device().createCommandPool(command_pool_info);
    } catch (std::runtime_error& e) {
        effect::log_err(e.what(), std::source_location::current(), true);
    }

    auto command_buffer_info = vk::CommandBufferAllocateInfo{}
                                   .setCommandBufferCount(1)
                                   .setCommandPool(command_pool)
                                   .setLevel(vk::CommandBufferLevel::ePrimary);
    try {
        auto command_buffers =
            device.device().allocateCommandBuffers(command_buffer_info);
        if (!command_buffers.empty()) {
            command_buffer = command_buffers[0];
        } else {
            throw std::runtime_error("Failed to allocate command buffers");
        }
    } catch (std::runtime_error& e) {
        effect::log_err(e.what(), std::source_location::current(), true);
    }

    return {queue,
            queue_family ? *queue_family : 0,
            queue_family ? true : false,
            semaphore,
            command_pool,
            command_buffer};
} */
