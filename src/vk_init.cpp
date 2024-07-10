#include "vk_init.h"
#include <vulkan/vulkan_structs.hpp>

namespace effect {

namespace init {

vk::CommandPoolCreateInfo
command_pool_create_info(uint32_t queue_family_index,
                         vk::CommandPoolCreateFlags flags) {
    return vk::CommandPoolCreateInfo{}
        .setQueueFamilyIndex(queue_family_index)
        .setFlags(flags);
}

vk::CommandBufferAllocateInfo
command_buffer_allocate_info(vk::CommandPool command_pool, uint32_t count) {
    return vk::CommandBufferAllocateInfo{}
        .setCommandPool(command_pool)
        .setCommandBufferCount(count)
        .setLevel(vk::CommandBufferLevel::ePrimary);
}

} // namespace init

} // namespace effect
