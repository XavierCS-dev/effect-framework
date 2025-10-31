#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/buffers/buffer_writer.h"
#include "effect_vulkan/device/device.h"
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void BufferWriter::destroy(const Device& device) {
    m_staging_buffer.destroy(device);
}

template <typename T>
void BufferWriter::write_data_direct(const Device& device, std::span<T> data,
                                     Buffer& dst) {
    auto data_size = data.size_bytes();
    if (dst.m_allocation_info.size < data_size) {
        dst.realloc_no_copy(device, data_size);
    }

    vmaCopyMemoryToAllocation(device.allocator(), data.data(), dst.m_allocation,
                              0, data_size);
}
