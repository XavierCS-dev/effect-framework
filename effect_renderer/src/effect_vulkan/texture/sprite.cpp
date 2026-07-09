#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/texture/sprite.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "stb_image.h"
#include <span>

using namespace effect::renderer::vulkan;

void Sprite::load(const Device& device, TransferQueue& queue) {
    std::span<std::byte> raw_data(reinterpret_cast<std::byte*>(m_cpu_data.data),
                                  static_cast<size_t>(m_cpu_data.width) *
                                      m_cpu_data.height * m_cpu_data.channels);

    queue.transfer_image(device, raw_data, m_image, vk::ImageLayout::eUndefined,
                         vk::ImageLayout::eShaderReadOnlyOptimal);
}

void Sprite::destroy(const Device& device) {
    m_image.destroy(device);
    stbi_image_free(m_cpu_data.data);
    m_cpu_data.data = nullptr;
}
