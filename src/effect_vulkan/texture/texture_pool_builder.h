#ifndef EFFECT_VULKAN_TEXTURE_POOL_BUILDER_H
#define EFFECT_VULKAN_TEXTURE_POOL_BUILDER_H

#include "effect_renderer/util/util_macros.hpp"
#include "effect_vulkan/texture/texture_pool.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
namespace effect::api::vulkan {
class TexturePoolBuilder {
  public:
    SETTER(uint32_t, texture_limit, limit)
    SETTER(uint32_t, sampler_limit, limit)

    uint32_t texture_limit{};
    uint32_t sampler_limit{};

    TexturePool build(const Device& device);

  private:
};
} // namespace effect::api::vulkan

#endif
