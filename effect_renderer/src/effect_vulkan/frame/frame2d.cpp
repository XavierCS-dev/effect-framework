#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/data/uniform_data.hpp"
#include "frame2d.hpp"
#include "glm/ext/matrix_float4x4.hpp"

using namespace effect::renderer::vulkan;

void Frame2D::destroy(const Device& device, GPUResources& gpu_resources) {
    m_frame.destroy(device);
    gpu_resources.destroy_buffer(m_instance_buffer);
    gpu_resources.destroy_buffer(m_uniform_buffer);
}

void Frame2D::wait_and_reset(const Device& device) {
    m_frame.wait_and_reset(device);
    m_instance_offset = 0;
}

void Frame2D::write_uniform(const Device& device, TransferQueue& queue,
                            GPUResources& gpu_resources,
                            const UniformData& data) {
    m_uniform_data[0] = data;
    auto& uniform_buffer = *gpu_resources.get(m_uniform_buffer);
    queue.transfer_copy_less(device, std::as_bytes(std::span(m_uniform_data)),
                             uniform_buffer, 0);
}

size_t Frame2D::write_instance_data(const Device& device, TransferQueue& queue,
                                    GPUResources& gpu_resources,
                                    std::span<PixelActor2D> data) {
    auto& instance_buffer = *gpu_resources.get(m_instance_buffer);
    size_t required_size = m_instance_offset + data.size_bytes();
    if (instance_buffer.allocation_info.size < required_size) {
        queue.resize_buffer(device, instance_buffer,
                            required_size + (required_size / 2));
    }
    queue.transfer_copy_less(device, std::as_bytes(data), instance_buffer,
                             m_instance_offset);
    size_t offset = m_instance_offset;
    m_instance_offset += data.size_bytes();
    return offset / sizeof(PixelActor2D);
}
