#ifndef EFFECT_VK_INIT_H
#define EFFECT_VK_INIT_H

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

namespace init {

vk::CommandPoolCreateInfo
command_pool_create_info(uint32_t queue_family_index,
                         vk::CommandPoolCreateFlags flags);

vk::CommandBufferAllocateInfo
command_buffer_allocate_info(vk::CommandPool command_pool, uint32_t count);

} // namespace init

} // namespace effect

#endif
