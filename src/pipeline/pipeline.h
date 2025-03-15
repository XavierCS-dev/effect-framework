#ifndef EFFECT_PIPELINE_H
#define EFFECT_PIPELINE_H

#include "util_macros.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {

class Pipeline {
  public:
    Pipeline(vk::Pipeline pipeline, vk::PipelineLayout layout)
        : m_pipeline{pipeline}, m_layout{layout} {}

    GETTER(pipeline)
    GETTER(layout)
  private:
    vk::Pipeline m_pipeline;
    vk::PipelineLayout m_layout;
};

} // namespace effect

#endif
