#include "buffers.h"
#include "util.h"
#include "vk_mem_alloc.h"
#include <print>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

AllocatedBufferBuilder &
AllocatedBufferBuilder::set_allocation_size(size_t allocation_size) {
    this->allocation_size = allocation_size;
    return *this;
}

AllocatedBufferBuilder &
AllocatedBufferBuilder::set_usage(vk::BufferUsageFlags usage) {
    this->usage = usage;
    return *this;
}

AllocatedBufferBuilder &
AllocatedBufferBuilder::set_memory_usage(VmaMemoryUsage memory_usage) {
    this->memory_usage = memory_usage;
    return *this;
}

AllocatedBufferBuilder &
AllocatedBufferBuilder::set_allocator(VmaAllocator allocator) {
    this->allocator = allocator;
    return *this;
}

AllocatedBuffer AllocatedBufferBuilder::build() {
    if (allocator == nullptr) {
        std::println("Error (AllocatedBufferBuilder::Build()): Allocator not "
                     "initialised");
        std::abort();
    }

    VkBufferCreateInfo buffer_info =
        vk::BufferCreateInfo{}.setSize(allocation_size).setUsage(usage);

    VmaAllocationCreateInfo vma_alloc_info{};
    vma_alloc_info.usage = memory_usage;
    if (memory_usage != VMA_MEMORY_USAGE_GPU_ONLY)
        vma_alloc_info.flags = VMA_ALLOCATION_CREATE_MAPPED_BIT;
    AllocatedBuffer buffer{};
    buffer.allocator = allocator;
    vmaCreateBuffer(allocator, &buffer_info, &vma_alloc_info,
                    reinterpret_cast<VkBuffer *>(&buffer.buffer),
                    &buffer.allocation, &buffer.allocation_info);
    if (buffer.buffer == nullptr) {
        std::println("Error (AllocatedBufferBuilder::build()): Failed to "
                     "allocate buffer");
        std::abort();
    }
    return buffer;
}

void AllocatedBuffer::destroy() {
    vmaDestroyBuffer(allocator, buffer, allocation);
    this->allocator = nullptr;
    this->buffer = nullptr;
    this->allocator = nullptr;
    this->allocation_info = VmaAllocationInfo{};
}
