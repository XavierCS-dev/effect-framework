#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/image/image.hpp"

using namespace effect::renderer::vulkan;

void Image::destroy(const Device& device) {
    if (!m_alive) {
        effect::log_err("Attempted double free of texture!",
                        std::source_location::current(), true);
    }
    m_alive = false;
    device.device().destroyImageView(m_image_view);
    vmaDestroyImage(device.allocator(), m_image, m_allocation);
}

Image& Image::operator=(Image&& other) noexcept {
    if (!other.m_alive) {
        effect::log_err("Tried to move dead image into a new one!",
                        std::source_location::current(), true);
    }
    if (m_alive) {
        effect::log_err("Tried to overwrite a living image!",
                        std::source_location::current(), true);
    }
    other.m_alive = false;
    m_image = other.m_image;
    m_image_view = other.m_image_view;
    m_allocation = other.m_allocation;
    m_extent = other.m_extent;
    m_subresource_range = other.m_subresource_range;
    m_format = other.m_format;
    m_alive = true;
    return *this;
}
