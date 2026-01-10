#ifndef EFFECT_VULKAN_TEXTURE_BUILDER_H
#define EFFECT_VULKAN_TEXTURE_BUILDER_H

#include "effect_renderer/common.hpp"
#include "effect_renderer/util/util_macros.hpp"
#include "effect_vulkan/texture/texture.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class TextureBuilder {
  public:
    SETTER(vk::Extent2D, extent, extent)
    SETTER(vk::Format, format, format)
    SETTER(renderer::SamplerID, sampler, sampler)

    vk::Extent2D extent{};
    vk::Format format{};
    renderer::SamplerID sampler{};

    Texture build(const Device& device);

  private:
};

} // namespace effect::api::vulkan

#endif
