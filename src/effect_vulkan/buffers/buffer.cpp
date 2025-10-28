#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/image/image.h"

using namespace effect::api::vulkan;

void Buffer::destroy(const Device& device) {
    vmaDestroyBuffer(device.allocator(), m_buffer, m_allocation);
}
