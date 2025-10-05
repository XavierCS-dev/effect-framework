#ifndef EFFECT_VULKAN_PIPELINE_H
#define EFFECT_VULKAN_PIPELINE_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/device/device.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

class Pipeline {
  public:
    GETTER(pipeline)
    GETTER(layout)

    Pipeline(vk::Pipeline pipeline, vk::PipelineLayout layout)
        : m_pipeline{pipeline}, m_layout{layout} {}

    void destroy(const Device& device);

  private:
    vk::Pipeline m_pipeline{};
    vk::PipelineLayout m_layout{};
};

} // namespace effect::api::vulkan

#endif
