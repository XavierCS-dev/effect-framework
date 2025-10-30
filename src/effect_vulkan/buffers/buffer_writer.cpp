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
void BufferWriter::write_data(vk::CommandBuffer cmd, const Device& device,
                              std::span<T> data, Buffer& dst) {
    auto data_size = data.size_bytes();
    if (dst.m_allocation_info.size < data_size) {
        dst.realloc_no_copy(device, data_size);
    }
    if (m_staging_buffer.m_allocation_info.size < data_size) {
        m_staging_buffer.realloc_no_copy(device, data_size);
    }

    memcpy(m_staging_buffer.m_allocation_info.pMappedData, data.data(),
           data_size);
    auto buffer_copy =
        vk::BufferCopy2{}.setSrcOffset(0).setDstOffset(0).setSize(data_size);
    auto copy_info = vk::CopyBufferInfo2{}
                         .setSrcBuffer(m_staging_buffer.m_buffer)
                         .setDstBuffer(dst.m_buffer)
                         .setRegions(buffer_copy);
    cmd.copyBuffer2(copy_info);
}
