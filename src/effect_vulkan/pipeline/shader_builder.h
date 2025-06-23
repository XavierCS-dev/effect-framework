#ifndef EFFECT_VULKAN_SHADER_BUILDER_H
#define EFFECT_VULKAN_SHADER_BUILDER_H

#include "effect/descriptors/descriptors.h"
#include <vulkan/vulkan.hpp>
namespace effect::api::vulkan {

class ShaderBuilder {
  public:
    SETTER(ShaderDesc, desc, desc)
    ShaderDesc desc{};
    vk::ShaderModule build(vk::Device device);
};

} // namespace effect::api::vulkan

#endif
