#include "buffer.h"
#include "allocation_create_info.h"
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

void Buffer::destroy(VmaAllocator allocator) {
    vmaDestroyBuffer(allocator, this->m_buffer, this->m_allocation);
}
