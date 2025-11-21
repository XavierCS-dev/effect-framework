#include "effect/debug/logger.h"
#include "effect_vulkan/buffers/buffer_builder.h"
#include "vk_mem_alloc.h"
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

Buffer BufferBuilder::build(const Device& device) {
    vk::BufferUsageFlags buffer_usages{};
    VmaAllocationCreateInfo allocation_create_info{};
    switch (buffer_type) {
    case BufferType::eVertexDirect:
        allocation_create_info.requiredFlags |=
            static_cast<VkMemoryPropertyFlags>(
                vk::MemoryPropertyFlagBits::eDeviceLocal |
                vk::MemoryPropertyFlagBits::eHostVisible);
        allocation_create_info.flags |=
            VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
            VMA_ALLOCATION_CREATE_MAPPED_BIT;

        [[fallthrough]];
    case BufferType::eVertex:
        allocation_create_info.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eStorageBuffer |
                        vk::BufferUsageFlagBits::eShaderDeviceAddress;
        break;
    case BufferType::eIndexDirect:
        allocation_create_info.requiredFlags |=
            static_cast<VkMemoryPropertyFlags>(
                vk::MemoryPropertyFlagBits::eDeviceLocal |
                vk::MemoryPropertyFlagBits::eHostVisible);
        allocation_create_info.flags |=
            VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
            VMA_ALLOCATION_CREATE_MAPPED_BIT;

        [[fallthrough]];
    case BufferType::eIndex:
        allocation_create_info.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eIndexBuffer;
        break;
    case BufferType::eStaging:
        allocation_create_info.usage = VMA_MEMORY_USAGE_AUTO;
        allocation_create_info.flags |=
            VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
            VMA_ALLOCATION_CREATE_MAPPED_BIT;
        buffer_usages = vk::BufferUsageFlagBits::eTransferSrc;
        break;
    case BufferType::eGeneral:
        allocation_create_info.requiredFlags |=
            static_cast<VkMemoryPropertyFlags>(
                vk::MemoryPropertyFlagBits::eDeviceLocal |
                vk::MemoryPropertyFlagBits::eHostVisible);
        allocation_create_info.flags |=
            VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
            VMA_ALLOCATION_CREATE_MAPPED_BIT;
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eStorageBuffer |
                        vk::BufferUsageFlagBits::eShaderDeviceAddress;
        break;
    case BufferType::eUniform:
        allocation_create_info.requiredFlags |=
            static_cast<VkMemoryPropertyFlags>(
                vk::MemoryPropertyFlagBits::eDeviceLocal);
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eUniformBuffer;
        break;

    [[unlikely]]
    default:
        effect::log_err(std::format("Invalid buffer type received! Got: {}",
                                    static_cast<int>(buffer_type)),
                        std::source_location::current(), true);
    }
    auto buffer_create_info = vk::BufferCreateInfo{}
                                  .setSize(initial_size)
                                  .setSharingMode(vk::SharingMode::eExclusive)
                                  .setUsage(buffer_usages);
    VkBufferCreateInfo create_info = buffer_create_info;

    VkBuffer buffer;
    VmaAllocation allocation;
    VmaAllocationInfo allocation_info;
    vmaCreateBuffer(device.allocator(), &create_info, &allocation_create_info,
                    &buffer, &allocation, &allocation_info);
    if (allocation == nullptr) {
        effect::log_err("Failed to allocate buffer!",
                        std::source_location::current(), true);
    }
    return {buffer, allocation, allocation_info, buffer_type};
}
