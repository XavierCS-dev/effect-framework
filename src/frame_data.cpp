#include "frame_data.h"
#include "descriptors.h"
#include "vk_init.h"
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

FrameDataBuilder &FrameDataBuilder::set_buffer_count(uint32_t buffer_count) {
    this->buffer_count = buffer_count;
    return *this;
}

FrameDataBuilder &
FrameDataBuilder::set_queue_family_index(uint32_t queue_family_index) {
    this->queue_family_index = queue_family_index;
    return *this;
}

FrameDataBuilder &
FrameDataBuilder::set_command_pool_flags(vk::CommandPoolCreateFlags flags) {
    this->command_pool_flags = flags;
    return *this;
}
FrameDataBuilder &
FrameDataBuilder::set_semaphore_flags(vk::SemaphoreCreateFlags flags) {
    this->semaphore_flags = flags;
    return *this;
}
FrameDataBuilder &
FrameDataBuilder::set_fence_flags(vk::FenceCreateFlags flags) {
    this->fence_flags = flags;
    return *this;
}

FrameDataBuilder &FrameDataBuilder::set_device(vk::Device device) {
    this->device = device;
    return *this;
}

FrameData FrameDataBuilder::build() {
    if (this->device == nullptr) {
        std::println("Error (FrameDataBuilder::build): Device not initialised");
        std::abort();
    }

    auto command_pool_info = init::command_pool_create_info(
        this->queue_family_index, this->command_pool_flags);
    auto command_pool = device.createCommandPool(command_pool_info);
    auto buffer_info =
        init::command_buffer_allocate_info(command_pool, this->buffer_count);
    auto command_buffer = device.allocateCommandBuffers(buffer_info).at(0);

    auto fence_info = vk::FenceCreateInfo{}.setFlags(this->fence_flags);
    auto semaphore_info =
        vk::SemaphoreCreateInfo{}.setFlags(this->semaphore_flags);
    auto render_fence = this->device.createFence(fence_info);
    auto swapchain_sempahore = this->device.createSemaphore(semaphore_info);
    auto render_sempahore = this->device.createSemaphore(semaphore_info);

    std::vector<PoolSizeRatio> frames_sizes = {
        {vk::DescriptorType::eStorageImage, 3},
        {vk::DescriptorType::eStorageBuffer, 3},
        {vk::DescriptorType::eUniformBuffer, 3},
        {vk::DescriptorType::eCombinedImageSampler, 4},
    };

    auto frame_descriptors = DescriptorAllocatorBuilder{}
                                 .set_set_count(1000)
                                 .set_handles(device)
                                 .set_pool_ratios(frames_sizes)
                                 .build();

    return FrameData{.command_pool = command_pool,
                     .command_buffer = command_buffer,
                     .swapchain_semaphore = swapchain_sempahore,
                     .render_fence = render_fence,
                     .render_semaphore = render_sempahore,
                     .frame_descriptors = frame_descriptors};
}

} // namespace effect
