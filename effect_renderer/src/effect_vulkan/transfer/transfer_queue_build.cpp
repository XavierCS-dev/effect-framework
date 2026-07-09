#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/queue/queue.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include <cstddef>
#include <memory>
#include <utility>

using namespace effect::renderer::vulkan;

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

    auto buffer_desc = BufferDesc{.device = desc.device,
                                  .name = "TransferQueue_StagingBuffer",
                                  .initial_size = 10000000,
                                  .type = BufferType::eStaging,
                                  .item_size = sizeof(std::byte)};

    auto staging_buffer = UnmanagedBuffer::build(buffer_desc);
    buffer_desc.name = "TransferQueue_InstantBuffer";
    auto instant_buffer = UnmanagedBuffer::build(buffer_desc);
    auto instant_fence =
        desc.device.device().createFence(fence_info.setFlags({}));
    auto cmd_pool = desc.device.device().createCommandPool(pool_info);
    cmd_info.setCommandPool(cmd_pool);
    auto cmds = desc.device.device().allocateCommandBuffers(cmd_info);

    return std::make_unique<TransferQueue>(
        desc.device.device(), desc.queue.queue(), semaphore,
        std::move(staging_buffer), std::move(instant_buffer), instant_fence,
        cmd_pool, std::move(cmds));
}
