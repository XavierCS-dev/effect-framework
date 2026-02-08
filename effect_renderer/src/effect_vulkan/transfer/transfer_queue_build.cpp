#include "effect_vulkan/constants.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/transfer/transfer_queue.h"
#include <memory>

using namespace effect::api::vulkan;

std::unique_ptr<TransferQueue>
TransferQueue::build(const TransferQueueDesc& desc) {
    auto semapore_type_info =
        vk::SemaphoreTypeCreateInfo{}
            .setSemaphoreType(vk::SemaphoreType::eTimeline)
            .setInitialValue(0);
    auto semaphore_info =
        vk::SemaphoreCreateInfo{}.setPNext(&semapore_type_info);

    auto semaphore = desc.device.device().createSemaphore(semaphore_info);

    auto fence_info =
        vk::FenceCreateInfo{}.setFlags(vk::FenceCreateFlagBits::eSignaled);
    auto pool_info = vk::CommandPoolCreateInfo{}.setQueueFamilyIndex(
        desc.queue.queue_family());
    // the pool to alloc from is set in the loop
    auto cmd_info = vk::CommandBufferAllocateInfo{}
                        .setLevel(vk::CommandBufferLevel::ePrimary)
                        .setCommandBufferCount(10);

    auto buffer_builder = BufferBuilder<uint8_t>{}
                              .set_initial_size(10000000) // About 10MB
                              .set_buffer_type(BufferType::eStaging);

    std::vector<TransferFrame> transfer_frames{};
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        auto staging_buffer = buffer_builder.build_unmanaged(desc.device);
        auto instant_buffer = buffer_builder.build_unmanaged(desc.device);
        auto instant_fence = desc.device.device().createFence(fence_info);
        auto cmd_pool = desc.device.device().createCommandPool(pool_info);
        cmd_info.setCommandPool(cmd_pool);
        auto cmds = desc.device.device().allocateCommandBuffers(cmd_info);
        transfer_frames.emplace_back(std::move(staging_buffer),
                                     std::move(instant_buffer), instant_fence,
                                     cmd_pool, std::move(cmds));
    }

    return std::make_unique<TransferQueue>(
        desc.device.device(), desc.queue.queue(), std::move(transfer_frames),
        semaphore);
}
