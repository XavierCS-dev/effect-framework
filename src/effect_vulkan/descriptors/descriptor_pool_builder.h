#ifndef EFFECT_VULKAN_DESCRIPTOR_POOL_BUILDER_H
#define EFFECT_VULKAN_DESCRIPTOR_POOL_BUILDER_H

#include "effect/util/util_macros.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class DescriptorPoolBuilder {
  public:
    SETTER(vk::DescriptorPoolSize, pool_size, pool_size)
    SETTER(uint32_t, max_sets, max_sets)
    vk::DescriptorPoolSize pool_size{};
    uint32_t max_sets{};
};

} // namespace effect::api::vulkan

#endif
