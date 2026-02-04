#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/transfer/transfer_queue.h"
#include "effect_vulkan/transfer/transfer_queue_builder.h"
#include "vulkan/vulkan.hpp"
#include <memory>
#include <utility>
#include <vector>

using namespace effect::api::vulkan;

std::unique_ptr<TransferQueue> TransferQueueBuilder::build(const Device& device,
                                                           const Queue& queue) {
    auto semapore_type_info =
        vk::SemaphoreTypeCreateInfo{}
            .setSemaphoreType(vk::SemaphoreType::eTimeline)
            .setInitialValue(0);
    auto semaphore_info =
        vk::SemaphoreCreateInfo{}.setPNext(&semapore_type_info);

    auto semaphore = device.device().createSemaphore(semaphore_info);

    auto fence_info =
        vk::FenceCreateInfo{}.setFlags(vk::FenceCreateFlagBits::eSignaled);
    auto pool_info =
        vk::CommandPoolCreateInfo{}.setQueueFamilyIndex(queue.queue_family());
    // the pool to alloc from is set in the loop
    auto cmd_info = vk::CommandBufferAllocateInfo{}
                        .setLevel(vk::CommandBufferLevel::ePrimary)
                        .setCommandBufferCount(10);

    auto buffer_builder = BufferBuilder<uint8_t>{}
                              .set_initial_size(10000000) // About 10MB
                              .set_buffer_type(BufferType::eStaging);

    std::vector<TransferFrame> transfer_frames{};
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        auto staging_buffer = buffer_builder.build_unmanaged(device);
        auto instant_buffer = buffer_builder.build_unmanaged(device);
        auto instant_fence = device.device().createFence(fence_info);
        auto cmd_pool = device.device().createCommandPool(pool_info);
        cmd_info.setCommandPool(cmd_pool);
        auto cmds = device.device().allocateCommandBuffers(cmd_info);
        transfer_frames.emplace_back(std::move(staging_buffer),
                                     std::move(instant_buffer), instant_fence,
                                     cmd_pool, std::move(cmds));
    }

    return std::make_unique<TransferQueue>(
        device.device(), queue.queue(), std::move(transfer_frames), semaphore);
}
