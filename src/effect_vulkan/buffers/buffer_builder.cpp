#include "effect/debug/logger.h"
#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/common.h"
#include "vk_mem_alloc.h"
#include <format>
#include <print>
#include <vulkan/vk_enum_string_helper.h>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect::api::vulkan;

Buffer BufferBuilder::build(const Device& device) {
    vk::BufferUsageFlags buffer_usages{};
    VmaAllocationCreateInfo allocation_create_info{};
    /*
            allocation_create_info.requiredFlags |=
            static_cast<VkMemoryPropertyFlags>(
                vk::MemoryPropertyFlagBits::eDeviceLocal |
                vk::MemoryPropertyFlagBits::eHostVisible);
        allocation_create_info.flags |=
            VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
            VMA_ALLOCATION_CREATE_MAPPED_BIT;

    */
    switch (buffer_type) {
    case BufferType::eVertex:
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eStorageBuffer |
                        vk::BufferUsageFlagBits::eShaderDeviceAddress;
        break;
    case BufferType::eIndex:
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eIndexBuffer;
        break;
    case BufferType::eStaging:
        buffer_usages = vk::BufferUsageFlagBits::eTransferSrc;
        break;
    case BufferType::eGeneral:
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eStorageBuffer |
                        vk::BufferUsageFlagBits::eShaderDeviceAddress;
        break;
    case BufferType::eUniform:
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eUniformBuffer;
        break;
    [[unlikely]]
    default:
        effect::log_err(std::format("Invalid buffer type received! Got: {}",
                                    static_cast<int>(buffer_type)),
                        std::source_location::current(), true);
    }

    // Problem..prefer device..it is guaranteed to be host visible, so if there
    // is not enough host visible device local memory, it might allocate host
    // memory instead of choosing to allocate device local only memory

    allocation_create_info.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    if (buffer_type != BufferType::eStaging) {
        allocation_create_info.requiredFlags =
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT |
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
    }
    allocation_create_info.preferredFlags =
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT |
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
    allocation_create_info.flags |=
        VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;

    auto buffer_create_info = vk::BufferCreateInfo{}
                                  .setSize(initial_size)
                                  .setSharingMode(vk::SharingMode::eExclusive)
                                  .setUsage(buffer_usages);
    VkBufferCreateInfo create_info = buffer_create_info;

    VkBuffer buffer;
    VmaAllocation allocation;
    VmaAllocationInfo allocation_info;
    auto alloc_res = vmaCreateBuffer(device.allocator(), &create_info,
                                     &allocation_create_info, &buffer,
                                     &allocation, &allocation_info);

    auto host_visible = true;

    // Don't know if it is slower to check carefully before hand or fail the
    // allocations and continue
    if (allocation == nullptr) {
        if (buffer_type == BufferType::eStaging) {
            effect::log_err(std::format("Failed to allocate staging buffer! {}",
                                        string_VkResult(alloc_res)),
                            std::source_location::current(), true);
        }
        host_visible = false;
        allocation_create_info.flags ^=
            VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
        alloc_res = vmaCreateBuffer(device.allocator(), &create_info,
                                    &allocation_create_info, &buffer,
                                    &allocation, &allocation_info);
    }
    if (allocation == nullptr) {
        allocation_create_info.requiredFlags ^=
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
        alloc_res = vmaCreateBuffer(device.allocator(), &create_info,
                                    &allocation_create_info, &buffer,
                                    &allocation, &allocation_info);
    }
    if (allocation == nullptr) {
        effect::log_err(std::format("Failed to allocate buffer! {}",
                                    string_VkResult(alloc_res)),
                        std::source_location::current(), true);
    }
    return {buffer, allocation, allocation_info, buffer_type, host_visible};
}
