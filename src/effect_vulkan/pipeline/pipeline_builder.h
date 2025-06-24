#ifndef EFFECT_VULKAN_GRAPHICS_PIPELINE_BUILDER_H
#define EFFECT_VULKAN_GRAPHICS_PIPELINE_BUILDER_H

#include "effect/descriptors/pipeline_descriptors.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include <vulkan/vulkan_enums.hpp>
namespace effect::api::vulkan {
class GraphicsPipelineBuilder {
  public:
    SETTER(effect::GraphicsPipelineDesc, desc, desc)

    effect::GraphicsPipelineDesc desc{};

    Pipeline build(vk::Device device);

  private:
};
} // namespace effect::api::vulkan

#endif
