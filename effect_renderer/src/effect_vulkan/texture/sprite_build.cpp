#include "effect_common/debug/error.hpp"
#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/texture/sprite.hpp"
#include "stb_image.h"
#include "vulkan/vulkan.hpp"
#include <expected>
#include <span>
#include <utility>

using namespace effect::renderer::vulkan;

std::expected<Sprite, effect::common::SpriteError>
Sprite::build(SpriteDesc desc) {
    ImageData img_data{};
    img_data.data = stbi_load(desc.path.c_str(), &img_data.width,
                              &img_data.height, &img_data.channels, 4);
    if (img_data.data == nullptr) {
        return std::unexpected("Failed to load image file");
    }
    auto image = Image::build(
        {.device = desc.device,
         .memory_usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
         .mip_levels = 1,
         .aspect_mask = vk::ImageAspectFlagBits::eColor,
         .usages = vk::ImageUsageFlagBits::eSampled |
                   vk::ImageUsageFlagBits::eTransferDst,
         .format = vk::Format::eR8G8B8A8Srgb,
         .extent = vk::Extent3D{static_cast<uint32_t>(img_data.width),
                                static_cast<uint32_t>(img_data.height), 1}});

    return Sprite{std::move(image), std::move(img_data)};
}
