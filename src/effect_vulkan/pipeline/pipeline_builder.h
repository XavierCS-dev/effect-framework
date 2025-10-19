#ifndef EFFECT_VULKAN_GRAPHICS_PIPELINE_BUILDER_H
#define EFFECT_VULKAN_GRAPHICS_PIPELINE_BUILDER_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

/*
Problem: I will have two pipelines, the post processing pipeline and a draw
pipeline. They will contain different descriptors and layouts etc. Should I be
using specific pipeline and layout builders...or generic with parameters.
Specific is much simpler, but possibly more duplicate code.

Specific:
Pros:
+ Simpler to use, just use enum to select type and it does everything.
+ More reliable..less scenarios to test.
+ Simpler to program, separate pipeline classes means they can hold named
descriptor variables, and just what they need.

Cons:
- Less flexible
- Putting descriptors in the pipeline may make descriptor indexing more
difficult

Can the descriptors be stored somewhere else?
Maybe a unordered set in the renderer? Or in the frames in flight!

*/

namespace effect::api::vulkan {

enum class PipelineType {
    eDraw,
    ePostProcess,
};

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
    SETTER(std::vector<ShaderStage>, shaders, shaders)
    SETTER_EMPLACE(ShaderStage, shaders, shader)
    SETTER(std::vector<vk::DescriptorSetLayout>, layouts, layout)
    SETTER_EMPLACE(vk::DescriptorSetLayout, layouts, layout)
    SETTER(PipelineType, pipeline_type, pipeline_type)

    vk::PipelineLayout pipeline_layout{};
    vk::Format out_attachment_format{};
    std::vector<ShaderStage> shaders{};
    std::vector<vk::DescriptorSetLayout> layouts{};
    PipelineType pipeline_type{};

    Pipeline build(const Device& device);

  private:
};

} // namespace effect::api::vulkan

#endif
