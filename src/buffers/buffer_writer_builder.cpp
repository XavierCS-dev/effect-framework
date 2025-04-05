#include "buffer_writer_builder.h"
#include "buffer_builder.h"
#include "buffer_writer.h"
#include "vma.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

using namespace effect;

BufferWriter BufferWriterBuilder::build(VulkanHandles& handles,
                                        VmaAllocator allocator) {
    std::array<uint32_t, 1> queue_family = {
        handles.graphics_queue.queue_family};
    auto staging_buffer =
        BufferBuilder{}
            .set_queue_family_indices(queue_family)
            .set_allocation_flags(
                VmaAllocationCreateFlagBits::VMA_ALLOCATION_CREATE_MAPPED_BIT |
                VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT)
            .set_property_flags(vk::MemoryPropertyFlagBits::eHostVisible)
            .set_memory_usage(VmaMemoryUsage::VMA_MEMORY_USAGE_AUTO_PREFER_HOST)
            .set_usage_flags(vk::BufferUsageFlagBits::eTransferDst |
                             vk::BufferUsageFlagBits::eTransferSrc)
            .set_size(1000000)
            .build(allocator);
    return BufferWriter{staging_buffer};
}
