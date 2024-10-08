#ifndef EFFECT_MESH_H
#define EFFECT_MESH_H

#include "buffers.h"
#include "vertex.h"
#include "vulkan_handles.h"
#include <cstdint>
#include <functional>
#include <vulkan/vulkan_handles.hpp>
namespace effect {

struct GPUMeshBuffers {
    AllocatedBuffer index_buffer;
    AllocatedBuffer vertex_buffer;
    vk::DeviceAddress vertex_buffer_address;
    size_t index_buffer_size{};
    size_t vertex_buffer_size{};
};

class GPUMeshBuffersBuilder {
  public:
    size_t index_buffer_size{};
    size_t vertex_buffer_size{};
    VmaAllocator allocator{nullptr};
    vk::Device device{nullptr};

    GPUMeshBuffersBuilder &set_index_buffer_size(size_t index_buffer_size);
    GPUMeshBuffersBuilder &set_vertex_buffer_size(size_t vertex_buffer_size);
    GPUMeshBuffersBuilder &set_device(vk::Device device);
    GPUMeshBuffersBuilder &set_allocator(VmaAllocator allocator);

    GPUMeshBuffers build();
};

} // namespace effect

#endif
