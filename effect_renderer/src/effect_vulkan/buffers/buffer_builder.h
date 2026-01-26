#ifndef EFFECT_VULKAN_BUFFER_BUILDER_H
#define EFFECT_VULKAN_BUFFER_BUILDER_H

#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/device/device.h"
#include <cstddef>
#include <effect_common/debug/logger.hpp>
#include <effect_common/util/util_macros.hpp>
#include <source_location>
#include <vulkan/vk_enum_string_helper.h>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

namespace effect::api::vulkan {

template <typename T> class Buffer;

template <typename T> class BufferBuilder {
  public:
    SETTER(size_t, initial_size, size)
    SETTER(BufferType, buffer_type, type)

    size_t initial_size{};
    BufferType buffer_type{};
    UnmanagedBuffer<T> build_unmanaged(const Device& device);
    ManagedBuffer<T> build_managed(const Device& device);

  private:
};

template <typename T>
ManagedBuffer<T> BufferBuilder<T>::build_managed(const Device& device) {
    return {build_unmanaged(device), BufferAllocator<T>{initial_size}};
}

template <typename T>
UnmanagedBuffer<T> BufferBuilder<T>::build_unmanaged(const Device& device) {
    // 16 byte align, may not be correct for all allocations..more research
    // needed
    auto initial_size_bytes =
        256u * (((initial_size * sizeof(T)) + 255u) / 256u);
    vk::BufferUsageFlags buffer_usages{};
    VmaAllocationCreateInfo allocation_create_info{};
    switch (buffer_type) {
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
        effect::log_err(std::format("Invalid buffer type received! Got: {}",
                                    static_cast<int>(buffer_type)),
                        std::source_location::current(), true);
    }

    allocation_create_info.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    allocation_create_info.preferredFlags =
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT |
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
    allocation_create_info.flags |=
        VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;

    auto buffer_create_info = vk::BufferCreateInfo{}
                                  .setSize(initial_size_bytes)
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
        host_visible = false;
        if (buffer_type == BufferType::eStaging) {
            effect::log_err(std::format("Failed to allocate staging buffer! {}",
                                        string_VkResult(alloc_res)),
                            std::source_location::current(), true);
        }
        allocation_create_info.flags ^=
            VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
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

} // namespace effect::api::vulkan

#endif
