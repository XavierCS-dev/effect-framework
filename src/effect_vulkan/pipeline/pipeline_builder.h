#ifndef EFFECT_VULKAN_GRAPHICS_PIPELINE_BUILDER_H
#define EFFECT_VULKAN_GRAPHICS_PIPELINE_BUILDER_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

struct ShaderStage {
    SETTER(vk::ShaderStageFlagBits, stage, stage)
    SETTER(std::string, path, path)
    SETTER(std::string, entry_point, entry_point)

    vk::ShaderStageFlagBits stage{};
    std::string path{};
    std::string entry_point{};
};

class PipelineBuilder {
  public:
    SETTER(vk::PipelineLayout, pipeline_layout, layout)
    SETTER(vk::Format, out_attachment_format, format)
    SETTER_EMPLACE(ShaderStage, shaders, shader)

    vk::PipelineLayout pipeline_layout{};
    vk::Format out_attachment_format{};
    std::vector<ShaderStage> shaders{};

    Pipeline build(const Device& device);

  private:
};

} // namespace effect::api::vulkan

#endif
