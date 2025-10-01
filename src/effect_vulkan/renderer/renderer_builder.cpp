#include "effect/descriptors/queue_descriptors.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/device/device_builder.h"
#include "effect_vulkan/device/instance_builder.h"
#include "effect_vulkan/queue/frame.h"
#include "effect_vulkan/queue/queue_builder.h"
#include "effect_vulkan/renderer/renderer.h"
#include "effect_vulkan/renderer/renderer_builder.h"
#include "effect_vulkan/swapchain/swapchain_builder.h"
#include "effect_vulkan/util/util.h"

#include <array>
#include <ranges>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

Renderer RendererBuilder::build(Instance&& instance) {

    auto device =
        DeviceBuilder{}.set_surface(surface).build(instance.vkb_instance());

    auto queue = QueueBuilder{}.set_graphics_queue(true).build(
        device.device(), device.vkb_device());

    auto swapchain =
        SwapchainBuilder{}
            .set_extent(window_dimensions)
            .set_swapchain_format(vk::Format::eR16G16B16A16Sfloat)
            .set_present_mode(present_mode)
            .set_surface(surface)
            .build(device.device(), device.physical_device(), queue.queue());

    auto pool_info =
        vk::CommandPoolCreateInfo{}.setQueueFamilyIndex(queue.queue_family());
    std::vector<Frame> frames{};
    for (auto i = 0; i < FRAMES_IN_FLIGHT; ++i) {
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
        auto timeline_semaphore =
            device.device().createSemaphore(semaphore_info);
        frames.emplace_back(pool, cmd_buffer, timeline_semaphore);
    }
    return Renderer{instance, device, queue, swapchain, frames};
}
