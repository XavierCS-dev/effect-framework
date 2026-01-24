#ifndef EFFECT_VULKAN_TEXTURE_BUILDER_H
#define EFFECT_VULKAN_TEXTURE_BUILDER_H

#include "effect_common/util/util_macros.hpp"
#include "effect_renderer/common.h"
#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/texture/texture.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class TextureBuilder {
  public:
    SETTER(vk::Extent2D, extent, extent)
    SETTER(vk::Format, format, format)
    SETTER(EfeSamplerID, sampler, sampler)
    SETTER(bool, create_mips, create)
    SETTER(const renderer::ImageData*, image_data, data)

    bool create_mips{};
    vk::Extent2D extent{};
    vk::Format format{};
    EfeSamplerID sampler{};
    const renderer::ImageData* image_data{nullptr};

    Texture build(const Device& device, const Queue& queue, DataWriter& writer);

  private:
};

} // namespace effect::api::vulkan

#endif
