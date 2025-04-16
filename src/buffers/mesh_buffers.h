#ifndef EFFECT_MESH_BUFFERS_H
#define EFFECT_MESH_BUFFERS_H

#include "buffer.h"
#include "vma.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan.hpp>

namespace effect {
struct MeshBuffers {
    Buffer vertex_buffer;
    Buffer index_buffer;
    vk::DeviceAddress vertex_buffer_address;

    void destroy(VmaAllocator allocator);
};
} // namespace effect

#endif
