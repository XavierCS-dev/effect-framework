#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/device/device.hpp"
#include "vulkan/vulkan.hpp"
#include <string_view>
#include <vulkan/vk_enum_string_helper.h>
#include <vulkan/vulkan_core.h>

using namespace effect::renderer::vulkan;

BufferAllocation effect::renderer::vulkan::allocate_vk_buffer(
    const Device& device, std::string_view buffer_name, BufferType buffer_type,
    const BufferAllocationInfo& allocation_info, size_t item_size) {

    auto info = allocation_info;
    info.buffer_info.size =
        256u * ((info.buffer_info.size * item_size + 255u) / 256u);

    BufferAllocation allocation{};
    VkBuffer buffer{};
    auto alloc_res = vmaCreateBuffer(
        device.allocator(), &info.buffer_info, &info.allocation_info, &buffer,
        &allocation.allocation, &allocation.allocation_info);

    allocation.host_visible = true;

    // Don't know if it is slower to check carefully before hand or fail the
    // allocations and continue
    if (allocation.allocation == nullptr) {
        allocation.host_visible = false;
        if (buffer_type == BufferType::eStaging) {
            effect::log_err(
                std::format("({}) Failed to allocate staging buffer! {}",
                            buffer_name, string_VkResult(alloc_res)),
                std::source_location::current(), true);
        }
        info.allocation_info.flags ^=
            VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
        alloc_res = vmaCreateBuffer(
            device.allocator(), &info.buffer_info, &info.allocation_info,
            &buffer, &allocation.allocation, &allocation.allocation_info);
    }
    if (allocation.allocation == nullptr) {
        effect::log_err(std::format("({}) Failed to allocate buffer! {}",
                                    buffer_name, string_VkResult(alloc_res)),
                        std::source_location::current(), true);
    }

    allocation.buffer = static_cast<vk::Buffer>(buffer);
    return allocation;
}

UnmanagedBuffer UnmanagedBuffer::build(const Device& device,
                                       const BufferDesc& desc) {
    vk::BufferUsageFlags buffer_usages{};
    VmaAllocationCreateInfo allocation_create_info{};
    switch (desc.type) {
    case BufferType::eVertex:
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eStorageBuffer |
                        vk::BufferUsageFlagBits::eShaderDeviceAddress |
                        vk::BufferUsageFlagBits::eTransferSrc;
        break;
    case BufferType::eIndex:
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eIndexBuffer |
                        vk::BufferUsageFlagBits::eTransferSrc;
        break;
    case BufferType::eStaging:
        allocation_create_info.requiredFlags |=
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
        buffer_usages = vk::BufferUsageFlagBits::eTransferSrc |
                        vk::BufferUsageFlagBits::eTransferDst;
        break;
    case BufferType::eGeneral:
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eStorageBuffer |
                        vk::BufferUsageFlagBits::eShaderDeviceAddress |
                        vk::BufferUsageFlagBits::eTransferSrc;
        break;
    case BufferType::eUniform:
        buffer_usages = vk::BufferUsageFlagBits::eTransferDst |
                        vk::BufferUsageFlagBits::eUniformBuffer |
                        vk::BufferUsageFlagBits::eTransferSrc;
        break;
    [[unlikely]]
    default:
        effect::log_err(
            std::format("({}), Invalid buffer type received! Got: {}",
                        desc.name, static_cast<int>(desc.type)),
            std::source_location::current(), true);
    }

    allocation_create_info.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    allocation_create_info.preferredFlags =
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT |
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
    allocation_create_info.flags |=
        VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;

    auto buffer_create_info = vk::BufferCreateInfo{}
                                  .setSize(desc.initial_size * desc.item_size)
                                  .setSharingMode(vk::SharingMode::eExclusive)
                                  .setUsage(buffer_usages);
    VkBufferCreateInfo create_info = buffer_create_info;

    BufferAllocationInfo buffer_alloc_info{
        .buffer_info = create_info, .allocation_info = allocation_create_info};
    auto buffer_allocation = allocate_vk_buffer(
        device, desc.name, desc.type, buffer_alloc_info, desc.item_size);

    return UnmanagedBuffer{std::string(desc.name),
                           buffer_allocation.buffer,
                           buffer_allocation.allocation,
                           buffer_allocation.allocation_info,
                           desc.type,
                           buffer_alloc_info,
                           buffer_allocation.host_visible,
                           desc.item_size};
}
