#ifndef EFFECT_BUFFER_BUILDER
#define EFFECT_BUFFER_BUILDER

#include "buffer.h"
#include "vma.h"
#include <vulkan/vulkan_enums.hpp>

namespace effect {
class BufferBuilder {
  public:
    Buffer build(VmaAllocator allocator);

    SETTER(void*, next, next)
    SETTER(vk::BufferCreateFlags, create_flags, flags)
    SETTER(vk::DeviceSize, size, size);
    SETTER(vk::BufferUsageFlags, usage_flags, flags)
    SETTER(VmaMemoryUsage, memory_usage, usage)
    SETTER(vk::SharingMode, sharing_mode, sharing_mode)
    SETTER(VmaAllocationCreateFlags, allocation_flags, flags)
    SETTER(vk::MemoryPropertyFlagBits, property_flags, flags)
    SETTER(std::span<uint32_t>, queue_family_indices, indices)

    void* next{};
    vk::BufferCreateFlags create_flags{};
    vk::DeviceSize size{};
    vk::BufferUsageFlags usage_flags{};
    VmaMemoryUsage memory_usage{};
    vk::SharingMode sharing_mode{vk::SharingMode::eExclusive};
    VmaAllocationCreateFlags allocation_flags{
        VmaAllocationCreateFlagBits::VMA_ALLOCATION_CREATE_MAPPED_BIT};
    vk::MemoryPropertyFlagBits property_flags{};
    std::span<uint32_t> queue_family_indices{};
};

} // namespace effect

#endif
