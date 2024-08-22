#include "mesh.h"
#include "buffers.h"
#include "immediate_submit.h"
#include "util.h"
#include "vk_init.h"
#include "vulkan_handles.h"
#include <print>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

GPUMeshBuffersBuilder &
GPUMeshBuffersBuilder::set_index_buffer_size(size_t index_buffer_size) {
    this->index_buffer_size = index_buffer_size;
    return *this;
}

GPUMeshBuffersBuilder &
GPUMeshBuffersBuilder::set_vertex_buffer_size(size_t vertex_buffer_size) {
    this->vertex_buffer_size = vertex_buffer_size;
    return *this;
}

GPUMeshBuffersBuilder &GPUMeshBuffersBuilder::set_device(vk::Device device) {
    this->device = device;
    return *this;
}

GPUMeshBuffersBuilder &
GPUMeshBuffersBuilder::set_allocator(VmaAllocator allocator) {
    this->allocator = allocator;
    return *this;
}

GPUMeshBuffers GPUMeshBuffersBuilder::build() {
    if (allocator == nullptr || device == nullptr) {
        std::println("Error (GPUMeshBuffers::Build): Handles uninitialised");
        std::abort();
    }

    GPUMeshBuffers surface{};
    surface.vertex_buffer =
        AllocatedBufferBuilder{}
            .set_allocation_size(vertex_buffer_size)
            .set_memory_usage(VMA_MEMORY_USAGE_GPU_ONLY)
            .set_usage(vk::BufferUsageFlagBits::eStorageBuffer |
                       vk::BufferUsageFlagBits::eTransferDst |
                       vk::BufferUsageFlagBits::eShaderDeviceAddress)
            .set_allocator(allocator)
            .build();
    surface.index_buffer =
        AllocatedBufferBuilder{}
            .set_allocation_size(index_buffer_size)
            .set_memory_usage(VMA_MEMORY_USAGE_GPU_ONLY)
            .set_usage(vk::BufferUsageFlagBits::eIndexBuffer |
                       vk::BufferUsageFlagBits::eTransferDst)
            .set_allocator(allocator)
            .build();
    auto device_address_info =
        vk::BufferDeviceAddressInfo{}.setBuffer(surface.vertex_buffer.buffer);
    surface.vertex_buffer_address =
        device.getBufferAddress(&device_address_info);
    surface.vertex_buffer_size = vertex_buffer_size;
    surface.index_buffer_size = index_buffer_size;
    return surface;
}
