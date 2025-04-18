#ifndef EFFECT_DESCRIPTOR_POOL_BUILDER_H
#define EFFECT_DESCRIPTOR_POOL_BUILDER_H

#include "descriptor_pool.h"
#include "util_macros.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan_structs.hpp>
namespace effect {

class DescriptorPoolBuilder {
    SETTER_EMPLACE(vk::DescriptorPoolSize, pool_sizes, pool_size)
    SETTER(std::vector<vk::DescriptorPoolSize>, pool_sizes, pool_sizes)

  public:
    DescriptorPool build(VulkanHandles& handles);
    std::vector<vk::DescriptorPoolSize> pool_sizes{};
};

} // namespace effect

#endif
