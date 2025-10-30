#include "effect_vulkan/buffers/buffer.h"
#include "vk_mem_alloc.h"

using namespace effect::api::vulkan;

void Buffer::destroy(const Device& device) {
    vmaDestroyBuffer(device.allocator(), m_buffer, m_allocation);
}
