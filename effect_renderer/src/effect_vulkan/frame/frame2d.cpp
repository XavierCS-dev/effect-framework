#include "effect_renderer/primitives/uniform_data.hpp"
#include "frame2d.hpp"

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
                            const SpriteUniformData& data) {
    m_uniform_data[0] = data;
    queue.transfer_copy_less<SpriteUniformData>(device, m_uniform_data,
                                                m_uniform_buffer, 0);
}

void Frame2D::write_instance_data(const Device& device, TransferQueue& queue,
                                  std::span<SpriteInstance> data) {
    queue.transfer_copy_less<SpriteInstance>(device, data, m_instance_buffer,
                                             m_instance_offset);
    m_instance_offset += data.size_bytes();
}
