#ifndef EFFECT_PIPELINE_BUILDER_H
#define EFFECT_PIPELINE_BUILDER_H

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class PipelineBuilder {
  public:
    PipelineBuilder& set_create_flags(vk::PipelineCreateFlags flags);
    PipelineBuilder& set_pnext(void* pnext);

    vk::PipelineCreateFlags flags{};
    void* pnext{};
};

} // namespace effect
#endif
