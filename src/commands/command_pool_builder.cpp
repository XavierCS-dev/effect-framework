#include "command_pool_builder.h"
#include "commands_util.h"
#include "vulkan_handles.h"
#include <queue>
#include <vulkan/vulkan_structs.hpp>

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
    auto timeline_semaphore_info =
        vk::SemaphoreCreateInfo{}.setFlags({}).setPNext(&semaphore_type_info);
    auto timeline_semaphore =
        handles.device.createSemaphore(timeline_semaphore_info);
    auto regular_semaphore_info = vk::SemaphoreCreateInfo{};
    auto regular_semaphore =
        handles.device.createSemaphore(regular_semaphore_info);
    auto command_pool_info = vk::CommandPoolCreateInfo{}.setQueueFamilyIndex(
        handles.graphics_queue.queue_family);
    auto command_pool = handles.device.createCommandPool(command_pool_info);
    auto buffers = this->allocate_buffers(command_pool, handles.device);
    std::vector<vk::CommandBuffer> available_buffers{};
    for (auto buffer : buffers) {
        available_buffers.emplace_back(buffer);
    }
    // This is fine since cmd buffer handles are pointers
    auto active_buffer = available_buffers.back();
    available_buffers.pop_back();
    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);

    active_buffer.begin(begin_info);

    return CommandPool{timeline_semaphore, regular_semaphore, command_pool,
                       available_buffers, active_buffer};
}
