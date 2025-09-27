#include "effect/descriptors/queue_descriptors.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/device/instance_builder.h"
#include "effect_vulkan/queue/frame.h"
#include "effect_vulkan/renderer/renderer.h"
#include "effect_vulkan/renderer/renderer_builder.h"
#include "effect_vulkan/util/util.h"

#include <array>
#include <ranges>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

Renderer RendererBuilder::build() {

    auto instance = InstanceBuilder{}
                        .set_app_name(desc.app_name)
                        .set_api_version({1, 4, 0})
#ifndef NDEBUG
                        .set_debug_enable(true)
#endif
                        .build();

    auto device = instance.create_device({});
    auto queue = device.create_queue(QueueDesc{}.set_graphics_queue(true));
    auto swapchain =
        device.create_swapchain(SwapchainDesc{}
                                    .set_extent(desc.window_dimensions)
                                    .set_present_mode(desc.present_mode),
                                queue);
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
