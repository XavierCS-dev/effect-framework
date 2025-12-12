#ifndef EFFECT_VULKAN_TEXTURE_POOL_BUILDER_H
#define EFFECT_VULKAN_TEXTURE_POOL_BUILDER_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/texture/texture_pool.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
namespace effect::api::vulkan {
class TexturePoolBuilder {
  public:
    SETTER(vk::Filter, filtering, filter)
    SETTER(bool, anisotropy_enable, enable)
    SETTER(uint32_t, texture_limit, limit)
    SETTER(uint32_t, sampler_limit, limit)

    vk::Filter filtering{};
    bool anisotropy_enable{};
    uint32_t texture_limit{};
    uint32_t sampler_limit{};

    TexturePool build(const Device& device);

  private:
};
} // namespace effect::api::vulkan

#endif
