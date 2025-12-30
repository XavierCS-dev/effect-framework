#include "VkBootstrap.h"
#include "effect/debug/logger.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/queue/queue_builder.h"
#include <cstddef>
#include <source_location>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect::api::vulkan;

Queue QueueBuilder::build(const Device& device) {
    vk::Queue queue{};
    uint32_t queue_family{};
    bool found_queue{false};
    auto queue_families = device.vkb_device().queue_families;
    VkQueueFlags desired_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;
    for (size_t i = 0; i < queue_families.size(); ++i) {
        auto& properties = queue_families[i];
        if ((properties.queueFlags & desired_flags) == desired_flags) {
            queue_family = i;
            found_queue = true;
            break;
        }
    }

    if (!found_queue) {
        effect::log_err(std::format("Failed to find suitable graphics queue"),
                        std::source_location::current(), true);
    }

    queue = device.device().getQueue(queue_family, 0);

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
