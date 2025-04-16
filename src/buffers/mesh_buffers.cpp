#include "mesh_buffers.h"
#include "vulkan_handles.h"

using namespace effect;

void MeshBuffers::destroy(VmaAllocator allocator) {
    this->vertex_buffer.destroy(allocator);
    this->index_buffer.destroy(allocator);
}
