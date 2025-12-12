#include "effect_vulkan/image/image_builder.h"
#include "effect_vulkan/texture/texture.h"
#include "effect_vulkan/texture/texture_builder.h"

using namespace effect::api::vulkan;

Texture TextureBuilder::build(const Device& device) {
    auto image = ImageBuilder{}
                     .set_aspect_mask(vk::ImageAspectFlagBits::eColor)
                     .set_format(format)
                     .set_memory_usage(VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE)
                     .set_usages(vk::ImageUsageFlagBits::eTransferDst |
                                 vk::ImageUsageFlagBits::eSampled)
                     .set_extent({extent.width, extent.height, 1})
                     .build(device);

    return Texture{0, sampler, std::move(image)};
}
