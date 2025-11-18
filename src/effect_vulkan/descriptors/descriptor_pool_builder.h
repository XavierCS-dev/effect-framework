#ifndef EFFECT_VULKAN_DESCRIPTOR_POOL_BUILDER_H
#define EFFECT_VULKAN_DESCRIPTOR_POOL_BUILDER_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class DescriptorPoolBuilder {
  public:
    SETTER(std::vector<vk::DescriptorPoolSize>, pool_sizes, pool_size)
    SETTER_EMPLACE(vk::DescriptorPoolSize, pool_sizes, pool_size)
    SETTER(vk::DescriptorPoolCreateFlags, flags, flags)

    DescriptorPool build(const Device& device);

    std::vector<vk::DescriptorPoolSize> pool_sizes{};
    vk::DescriptorPoolCreateFlags flags{};
};

} // namespace effect::api::vulkan

#endif
