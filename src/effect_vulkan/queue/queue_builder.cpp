#include "effect_vulkan/queue/queue_builder.h"
#include "VkBootstrap.h"
#include "effect/descriptors/descriptors.h"
#include "effect_vulkan/queue/frame.h"
#include "effect_vulkan/queue/frame_builder.h"
#include "effect_vulkan/queue/queue.h"
#include <algorithm>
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

    std::array<Frame, MAX_FRAMES> frames{
        FrameBuilder{}
            .set_desc(FrameDesc{}.set_queue_family(queue_family))
            .build(device),
        FrameBuilder{}
            .set_desc(FrameDesc{}.set_queue_family(queue_family))
            .build(device)};

    return Queue{frames, queue, queue_family, device};
}
