#include "command_pool_builder.h"
#include "commands_util.h"
#include "vulkan_handles.h"
#include <queue>

using namespace effect;

std::vector<vk::CommandBuffer>
CommandPoolBuilder::allocate_buffers(vk::CommandPool pool, vk::Device device) {
    // Current starting buffer count is 4...seems reasonable
    return allocate_command_buffers(device, pool, 4,
                                    vk::CommandBufferLevel::ePrimary);
}

CommandPool CommandPoolBuilder::build(VulkanHandles& handles) {
    auto semaphore_type_info =
        vk::SemaphoreTypeCreateInfo{}
            .setSemaphoreType(vk::SemaphoreType::eTimeline)
            .setInitialValue(0);
    auto semaphore_info =
        vk::SemaphoreCreateInfo{}.setFlags({}).setPNext(&semaphore_type_info);
    auto semaphore = handles.device.createSemaphore(semaphore_info);
    auto command_pool_info = vk::CommandPoolCreateInfo{}.setQueueFamilyIndex(
        this->queue_family_index);
    auto command_pool = handles.device.createCommandPool(command_pool_info);
    auto buffers = this->allocate_buffers(command_pool, handles.device);
    std::queue<vk::CommandBuffer> available_buffers{};
    for (auto buffer : buffers) {
        available_buffers.push(buffer);
    }

    return CommandPool{semaphore, command_pool, available_buffers};
}
