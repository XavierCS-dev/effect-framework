#include "frame2d.hpp"

using namespace effect::renderer::vulkan;

void Frame2D::destroy(const Device& device) {
    m_frame.destroy(device);
    m_instance_data.destroy(device);
    m_uniform_data.destroy(device);
}

void Frame2D::wait_and_reset(const Device& device) {
    m_frame.wait_and_reset(device);
}
