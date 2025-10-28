#include "effect_vulkan/buffers/buffer_writer_builder.h"
#include "vk_mem_alloc.h"
#include <vulkan/vulkan_enums.hpp>

using namespace effect::api::vulkan;

BufferWriter BufferWriterBuilder::build(const Device& device) {
    auto buffer_create_info =
        vk::BufferCreateInfo{}
            .setSize(128000000)
            .setSharingMode(vk::SharingMode::eExclusive)
            .setUsage(vk::BufferUsageFlagBits::eTransferDst |
                      vk::BufferUsageFlagBits::eTransferSrc);
    VkBufferCreateInfo create_info = buffer_create_info;
    VmaAllocationCreateInfo allocation_create_info{};
    allocation_create_info.usage = VMA_MEMORY_USAGE_AUTO;
    allocation_create_info.flags =
        VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
        VMA_ALLOCATION_CREATE_MAPPED_BIT;
    VkBuffer staging_buffer;
    VmaAllocation allocation;
    VmaAllocationInfo allocation_info;
    vmaCreateBuffer(device.allocator(), &create_info, &allocation_create_info,
                    &staging_buffer, &allocation, &allocation_info);
    return {staging_buffer};
}
