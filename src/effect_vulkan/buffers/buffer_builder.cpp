#include "effect_vulkan/buffers/buffer_builder.h"
#include "vk_mem_alloc.h"
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

Buffer BufferBuilder::build(const Device& device) {
    auto buffer_create_info = vk::BufferCreateInfo{}
                                  .setSize(initial_size)
                                  .setSharingMode(vk::SharingMode::eExclusive)
                                  .setUsage(usage);
    VkBufferCreateInfo create_info = buffer_create_info;
    VmaAllocationCreateInfo allocation_create_info{};
    allocation_create_info.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    VkBuffer buffer;
    VmaAllocation allocation;
    VmaAllocationInfo allocation_info;
    vmaCreateBuffer(device.allocator(), &create_info, &allocation_create_info,
                    &buffer, &allocation, &allocation_info);

    return {buffer, allocation, allocation_info};
}
