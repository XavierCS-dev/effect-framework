#include "effect_vulkan/queue/queue_builder.h"
#include "VkBootstrap.h"
#include "effect/descriptors/descriptors.h"
#include "effect_vulkan/queue/frame.h"
#include "effect_vulkan/queue/queue.h"
#include <print>
#include <unordered_map>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect::api::vulkan;

Queue QueueBuilder::build(vk::Device device, vkb::Device vkb_device) {
    vk::Queue queue{};
    uint32_t queue_family{};
    if (desc.graphics_queue == true) {
        auto r_queue = vkb_device.get_queue(vkb::QueueType::graphics);
        if (!r_queue.has_value()) {
            std::println("EFFECT VULKAN: Failed to get graphics queue: {}",
                         r_queue.error().message());
            std::abort();
        }
        queue = r_queue.value();
        auto r_queue_family =
            vkb_device.get_queue_index(vkb::QueueType::graphics);
        if (!r_queue_family.has_value()) {
            std::println(
                "EFFECT VULKAN: Failed to get graphics queue family: {}",
                r_queue_family.error().message());
            std::abort();
        }
        queue_family = r_queue_family.value();
    } else {
        std::println("EFFECT VULKAN: No queue types declared!");
        std::abort();
    }

    // TODO: Create rest of queue structure
    //

    std::array<Frame, MAX_FRAMES> frames{};
    uint64_t semaphore_init_value = 0;
    for (uint64_t i = 0; i < MAX_FRAMES; ++i) {
        auto pool_info =
            vk::CommandPoolCreateInfo{}.setQueueFamilyIndex(queue_family);
        vk::CommandPool pool;
        try {
            pool = device.createCommandPool(pool_info);
        } catch (vk::Result error) {
            std::println(
                "EFFECT VULKAN (QueueBuilder::build): Failed to create "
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
            std::println(
                "EFFECT VULKAN (QueueBuilder::build): Failed to allocate "
                "command buffers, {}",
                vk::to_string(error));
        }

        auto semaphore_type_info =
            vk::SemaphoreTypeCreateInfo{}
                .setInitialValue(semaphore_init_value)
                .setSemaphoreType(vk::SemaphoreType::eTimeline);
        auto semaphore_info =
            vk::SemaphoreCreateInfo{}.setPNext(&semaphore_type_info);
        vk::Semaphore timeline_semaphore;
        try {
            timeline_semaphore = device.createSemaphore(semaphore_info);
        } catch (vk::Result error) {
            std::println(
                "Effect Vulkan (QueueBuilder::build): Failed to create "
                "timeline semaphore: {}",
                vk::to_string(error));
            std::abort();
        }

        frames[i] = Frame{}
                        .set_renderpass_cmd(cmd_buffers[0])
                        .set_pool(pool)
                        .set_timeline_semaphore(timeline_semaphore)
                        .set_semaphore_target(semaphore_init_value);
    }

    return Queue{frames, queue, queue_family, device};
}
