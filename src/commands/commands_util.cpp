#include "commands_util.h"

using namespace effect;

std::vector<vk::CommandBuffer> effect::allocate_command_buffers(
    vk::Device device, vk::CommandPool cmd_pool, uint32_t buffer_count,
    vk::CommandBufferLevel buffer_level, void* next)

{
    auto allocate_info = vk::CommandBufferAllocateInfo{}
                             .setLevel(buffer_level)
                             .setCommandBufferCount(buffer_count)
                             .setPNext(next)
                             .setCommandPool(cmd_pool);
    return device.allocateCommandBuffers(allocate_info);
}
