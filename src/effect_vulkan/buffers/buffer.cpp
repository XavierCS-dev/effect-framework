#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/buffers/buffer_builder.h"
#include "vk_mem_alloc.h"

using namespace effect::api::vulkan;

void Buffer::destroy(const Device& device) {
    vmaDestroyBuffer(device.allocator(), m_buffer, m_allocation);
}

void Buffer::realloc_no_copy(const Device& device, size_t size) {
    auto buffer_type = m_buffer_type;
    auto new_buffer = BufferBuilder{}
                          .set_initial_size(size)
                          .set_buffer_type(buffer_type)
                          .build(device);
    destroy(device);
    *this = std::move(new_buffer);
}
