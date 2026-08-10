#ifndef EFFECT_VULKAN_PIPELINE_HPP
#define EFFECT_VULKAN_PIPELINE_HPP

#include "effect_common/util/util_macros.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/device/device.hpp"
#include "vulkan/vulkan.hpp"
#include <utility>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::renderer::vulkan {

class GPUResources;

struct PipelineDesc {
    PipelineType type;
    vk::Format out_attachment_format;
    bool enable_alpha;
    vk::BlendFactor src_colour_factor;
    vk::BlendFactor dst_colour_factor;
    bool enable_depth_testing;
    std::vector<ShaderStage> shaders;
    std::vector<vk::DescriptorSetLayout> layouts;
    std::vector<vk::PushConstantRange> push_constant_ranges{};
};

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

    static Pipeline build(const Device& device, const PipelineDesc& desc);
    void destroy(const Device& device);

    Pipeline& operator=(Pipeline&&) = delete;
    ~Pipeline() = default;

  private:
    friend GPUResources;
    vk::Pipeline m_pipeline;
    vk::PipelineLayout m_layout;
};

} // namespace effect::renderer::vulkan

#endif
