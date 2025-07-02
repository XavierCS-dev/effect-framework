#ifndef EFFECT_VULKAN_PIPELINE_H
#define EFFECT_VULKAN_PIPELINE_H

#include "effect/descriptors/pipeline_descriptors.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include <cmath>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

namespace effect::api::vulkan {

class Pipeline {
  public:
    GETTER_PRIVATE(pipeline)
    GETTER_PRIVATE(layout)
    GETTER_PRIVATE(device)

    Pipeline(vk::Pipeline pipeline, vk::PipelineLayout layout,
             vk::Device device)
        : m_pipeline{pipeline}, m_layout{layout}, m_device{device} {}

    void destroy();

  private:
    vk::Pipeline m_pipeline;
    vk::PipelineLayout m_layout;
    vk::Device m_device{};
};

} // namespace effect::api::vulkan

#endif
