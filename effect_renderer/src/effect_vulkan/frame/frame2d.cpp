#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/uniform_data.hpp"
#include "frame2d.hpp"
#include "glm/ext/matrix_float4x4.hpp"

using namespace effect::renderer::vulkan;

void Frame2D::destroy(const Device& device) {
    m_frame.destroy(device);
    m_instance_buffer.destroy(device);
    m_uniform_buffer.destroy(device);
}

void Frame2D::wait_and_reset(const Device& device) {
    m_frame.wait_and_reset(device);
    m_instance_offset = 0;
}

void Frame2D::write_uniform(const Device& device, TransferQueue& queue,
                            const UniformData& data) {
    m_uniform_data[0] = data;
    queue.transfer_copy_less<UniformData>(device, m_uniform_data,
                                          m_uniform_buffer, 0);
}

size_t Frame2D::write_instance_data(const Device& device, TransferQueue& queue,
                                    std::span<PixelActor2D> data) {
    size_t required_size = m_instance_offset + data.size_bytes();
    if (m_instance_buffer.allocation_size() < required_size) {
        m_instance_buffer = queue.resize_buffer(
            device, m_instance_buffer, required_size + (required_size / 2));
    }
    queue.transfer_copy_less<PixelActor2D>(device, data, m_instance_buffer,
                                           m_instance_offset);
    size_t offset = m_instance_offset;
    m_instance_offset += data.size_bytes();
    return offset / sizeof(PixelActor2D);
}
