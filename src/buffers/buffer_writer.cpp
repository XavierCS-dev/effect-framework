#include "buffer_writer.h"
#include "allocation_create_info.h"
#include "buffer.h"
#include "effect_debug.h"
#include "vk_mem_alloc.h"
#include "vulkan_handles.h"
#include <print>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

BufferWriterBuilder&
BufferWriterBuilder::set_queue_family_indices(std::span<uint32_t> indices) {
    this->queue_family_indices = indices;
    return *this;
}

BufferWriter BufferWriterBuilder::build(VmaAllocator allocator) {
    auto alloc_info =
        AllocationCreateInfo{}
            .set_memory_usage(VmaMemoryUsage::VMA_MEMORY_USAGE_AUTO_PREFER_HOST)
            .set_required_memory_flags(
                vk::MemoryPropertyFlagBits::eHostVisible);
    auto buffer = BufferBuilder{}
                      .set_queue_family_indices(this->queue_family_indices)
                      .set_size(1000000)
                      .set_allocation_create_info(alloc_info)
                      .set_usage_flags(vk::BufferUsageFlagBits::eTransferDst |
                                       vk::BufferUsageFlagBits::eTransferDst)
                      .build(allocator);
    return BufferWriter{buffer};
}

// I have no idea wtf is going on with these buffers, the descriptor stuff
// buffer device address, command buffers or rebar, need to find out lol
void BufferWriter::write_data(BufferWriteDescriptor write,
                              VmaAllocator allocator, CommandPool& pool,
                              VulkanHandles& handles) {
    if (write.size > write.dst.allocation_info().size) {
        std::println(
            "Write larger than dst buffer, buffer resize unimplemented");
        abort();
    } else if (write.size > (this->m_staging_buffer.allocation_info().size -
                             this->m_staging_buffer_head)) {

        std::println(
            "Write larger than staging buffer, buffer resize unimplemented");
        abort();
    }
    // Pretttyy sure this is blocking, so shouldn't be an issue
    vmaCopyMemoryToAllocation(allocator, write.data,
                              this->m_staging_buffer.allocation(), 0,
                              write.size);
    // In terms of synchronisation, currently not possible to check if
    // individual buffer is done Have to wait for all buffers to be done with
    // reset_buffers In short, CommandPool need to be rewritten
    pool.record(
        [&](vk::CommandBuffer buffer) {
            // The src offset depends on the staging buffer location
            auto cmd_cpy = vk::BufferCopy{}
                               .setSize(write.size)
                               .setSrcOffset(this->m_staging_buffer_head)
                               .setDstOffset(write.buffer_offset);
            buffer.copyBuffer(this->m_staging_buffer.buffer(),
                              write.dst.buffer(), cmd_cpy);
            return EffectError::Success;
        },
        handles);
    this->m_staging_buffer_head += write.size;
}

void BufferWriter::reset_staging_buffer_head() {
    this->m_staging_buffer_head = 0;
}

void BufferWriter::resize_buffer(Buffer& buffer) {
    // Will need to create a new buffer
    // Then copy contents of old buffer over
}
