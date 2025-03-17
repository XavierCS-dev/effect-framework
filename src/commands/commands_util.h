#ifndef EFFECT_COMMANDS_UTIL_H
#define EFFECT_COMMANDS_UTIL_H

#include <vulkan/vulkan.hpp>

namespace effect {

std::vector<vk::CommandBuffer> allocate_command_buffers(
    vk::Device device, vk::CommandPool cmd_pool, uint32_t buffer_count,
    vk::CommandBufferLevel buffer_level, void* next = nullptr);

}

#endif
