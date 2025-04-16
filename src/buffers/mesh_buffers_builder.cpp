#include "mesh_buffers_builder.h"
#include "allocation_create_info.h"
#include "buffer_builder.h"
#include "buffer_writer.h"
#include "image.h"
#include "mesh_buffers.h"
#include "vertex.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan_enums.hpp>

using namespace effect;

MeshBuffers MeshBuffersBuilder::build(VulkanHandles& handles,
                                      VmaAllocator allocator) {
    std::array<uint32_t, 1> queue_family = {
        handles.graphics_queue.queue_family};
    auto vertex_buffer =
        BufferBuilder{}
            .set_allocation_flags(
                VmaAllocationCreateFlagBits::VMA_ALLOCATION_CREATE_MAPPED_BIT |
                VmaAllocationCreateFlagBits::
                    VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT)
            .set_property_flags(vk::MemoryPropertyFlagBits::eDeviceLocal |
                                vk::MemoryPropertyFlagBits::eHostVisible)
            .set_memory_usage(
                VmaMemoryUsage::VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE)
            .set_usage_flags(vk::BufferUsageFlagBits::eVertexBuffer |
                             vk::BufferUsageFlagBits::eShaderDeviceAddress)
            .set_size(sizeof(Vertex) * this->vertices.size())
            .set_queue_family_indices(queue_family)
            .build(allocator);
    auto index_buffer =
        BufferBuilder{}
            .set_allocation_flags(
                VmaAllocationCreateFlagBits::VMA_ALLOCATION_CREATE_MAPPED_BIT |
                VmaAllocationCreateFlagBits::
                    VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT)
            .set_property_flags(vk::MemoryPropertyFlagBits::eDeviceLocal |
                                vk::MemoryPropertyFlagBits::eHostVisible)
            .set_memory_usage(
                VmaMemoryUsage::VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE)
            .set_usage_flags(vk::BufferUsageFlagBits::eIndexBuffer)
            .set_size(sizeof(Vertex) * this->vertices.size())
            .set_queue_family_indices(queue_family)
            .build(allocator);
    auto address = handles.device.getBufferAddress(
        vk::BufferDeviceAddressInfo{}.setBuffer(vertex_buffer.buffer()));
    auto vertex_write = BufferWriteDescriptor{vertex_buffer}
                            .set_data(this->vertices.data())
                            .set_buffer_offset(0)
                            .set_size(sizeof(Vertex) * this->vertices.size());
    auto index_write = BufferWriteDescriptor{index_buffer}
                           .set_data(this->indices.data())
                           .set_buffer_offset(0)
                           .set_size(sizeof(uint32_t) * this->indices.size());
    BufferWriter::write_data(vertex_write, allocator, handles);
    BufferWriter::write_data(index_write, allocator, handles);
    return MeshBuffers{vertex_buffer, index_buffer, address};
}
