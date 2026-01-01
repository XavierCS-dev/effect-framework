#ifndef EFFECT_VULKAN_TEXTURE_BUILDER_H
#define EFFECT_VULKAN_TEXTURE_BUILDER_H

#include "effect/common.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/texture/texture.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class TextureBuilder {
  public:
    SETTER(vk::Extent2D, extent, extent)
    SETTER(vk::Format, format, format)
    SETTER(SamplerID, sampler, sampler)

    vk::Extent2D extent{};
    vk::Format format{};
    SamplerID sampler{};

    Texture build(const Device& device);

  private:
};

} // namespace effect::api::vulkan

#endif
