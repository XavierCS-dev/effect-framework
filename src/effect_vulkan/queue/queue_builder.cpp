#include "VkBootstrap.h"
#include "effect/debug/logger.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/queue/queue_builder.h"
#include <source_location>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect::api::vulkan;

Queue QueueBuilder::build(const Device& device) {
    vk::Queue queue{};
    uint32_t queue_family{};
    if (!graphics_queue) {
        effect::log_err("Only graphics queues are supported!",
                        std::source_location::current(), true);
    }
    auto r_queue = device.vkb_device().get_queue(vkb::QueueType::graphics);
    if (!r_queue.has_value()) {
        effect::log_err(std::format("Failed to get graphics queue: {}",
                                    r_queue.error().message()),
                        std::source_location::current(), true);
    }
    queue = r_queue.value();
    auto r_queue_family =
        device.vkb_device().get_queue_index(vkb::QueueType::graphics);
    if (!r_queue_family.has_value()) {
        effect::log_err(std::format("Failed to get graphics queue family: {}",
                                    r_queue.error().message()),
                        std::source_location::current(), true);
    }
    queue_family = r_queue_family.value();

    auto pool_info =
        vk::CommandPoolCreateInfo{}.setQueueFamilyIndex(queue_family);
    auto pool = device.device().createCommandPool(pool_info);
    auto cmd_info = vk::CommandBufferAllocateInfo{}
                        .setCommandBufferCount(1)
                        .setCommandPool(pool)
                        .setLevel(vk::CommandBufferLevel::ePrimary);
    auto cmd = device.device().allocateCommandBuffers(cmd_info)[0];

    return Queue{queue, queue_family, cmd, pool};
}
