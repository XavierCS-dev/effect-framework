#ifndef EFFECT_DESCRIPTOR_SET_BUILDER_H
#define EFFECT_DESCRIPTOR_SET_BUILDER_H

#include "effect_renderer/util/util_macros.hpp"
#include "effect_vulkan/descriptors/descriptor_set.h"
#include "effect_vulkan/device/device.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
namespace effect::api::vulkan {

// build descriptor set layouts
// allocate them via the descriptor pool which is initialised with just the
// right amount. Proceed to use

class DescriptorSetBuilder {
  public:
    SETTER(vk::DescriptorSetLayoutCreateInfo, layout_info, info)

    vk::DescriptorSetLayoutCreateInfo layout_info{};
    DescriptorSet build(const Device& device);

  private:
};

} // namespace effect::api::vulkan

#endif
