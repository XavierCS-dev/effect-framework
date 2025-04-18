#ifndef EFFECT_DESCRIPTOR_SET_BUILDER_H
#define EFFECT_DESCRIPTOR_SET_BUILDER_H

#include "descriptor_set.h"
#include "util_macros.h"
#include "vulkan_handles.h"
#include <cstdint>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

namespace effect {

struct DescriptorDesc {
    SETTER(uint32_t, binding, binding)
    SETTER(uint32_t, descriptor_count, count)
    SETTER(vk::DescriptorType, descriptor_type, type)
    SETTER(vk::ShaderStageFlags, shader_stage, stage)

    uint32_t binding{};
    // Eg how many items will be accessed in an array of this descriptor
    uint32_t descriptor_count{};
    vk::DescriptorType descriptor_type{};
    vk::ShaderStageFlags shader_stage{};
};

class DescriptorSetBuilder {
  public:
    SETTER(std::vector<DescriptorDesc>, descriptors, descriptors)
    SETTER_EMPLACE(DescriptorDesc, descriptors, descriptor)

    DescriptorSet build(VulkanHandles& handles, vk::DescriptorPool pool);

    std::vector<DescriptorDesc> descriptors{};
};

} // namespace effect
#endif
