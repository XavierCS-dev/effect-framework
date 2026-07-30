#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/texture/sprite.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "stb_image.h"
#include <format>
#include <span>

using namespace effect::renderer::vulkan;

void Sprite::load(const Device& device, GPUResources& data,
                  TransferQueue& queue) {
    auto image_opt = data.get(m_image);
    if (!image_opt) {
        effect::log_err("Image used by sprite already destroyed",
                        std::source_location::current(), true);
    }
    auto& image = image_opt.value();
    std::span<std::byte> raw_data(reinterpret_cast<std::byte*>(m_cpu_data.data),
                                  static_cast<size_t>(m_cpu_data.width) *
                                      m_cpu_data.height * m_cpu_data.channels);

    queue.transfer_image(device, raw_data, image, vk::ImageLayout::eUndefined,
                         vk::ImageLayout::eShaderReadOnlyOptimal);
}

void Sprite::destroy() {
    stbi_image_free(m_cpu_data.data);
    m_cpu_data.data = nullptr;
}
