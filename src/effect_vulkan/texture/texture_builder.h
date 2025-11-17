#ifndef EFFECT_VULKAN_TEXTURE_BUILDER_H
#define EFFECT_VULKAN_TEXTURE_BUILDER_H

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
    SETTER(vk::Filter, filtering, filter)
    SETTER(bool, anisotropy_enable, enable)

    vk::Extent2D extent{};
    vk::Format format{};
    vk::Filter filtering{};
    bool anisotropy_enable{};

    Texture build(const Device& device);

  private:
};

} // namespace effect::api::vulkan

#endif
