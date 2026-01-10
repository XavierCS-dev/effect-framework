#ifndef EFFECT_VULKAN_PIPELINE_H
#define EFFECT_VULKAN_PIPELINE_H

#include "effect_renderer/util/util_macros.hpp"
#include "effect_vulkan/device/device.h"
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

class Pipeline {
  public:
    GETTER(pipeline)
    GETTER(layout)
    Pipeline(vk::Pipeline pipeline, vk::PipelineLayout layout)
        : m_pipeline{pipeline}, m_layout{layout} {}

    Pipeline(const Pipeline&) = delete;
    Pipeline& operator=(const Pipeline&) = delete;
    Pipeline(Pipeline&& other) noexcept
        : m_pipeline{std::exchange(other.m_pipeline, nullptr)},
          m_layout{std::exchange(other.m_layout, nullptr)} {}
    Pipeline& operator=(Pipeline&&) = delete;
    ~Pipeline() = default;

    void destroy(const Device& device);

  private:
    vk::Pipeline m_pipeline;
    vk::PipelineLayout m_layout;
};

} // namespace effect::api::vulkan

#endif
