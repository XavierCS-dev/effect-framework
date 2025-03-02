#include "pipeline_builder.h"
#include <vulkan/vulkan_enums.hpp>

using namespace effect;

PipelineBuilder&
PipelineBuilder::set_create_flags(vk::PipelineCreateFlags flags) {
    this->flags = flags;
    return *this;
}

PipelineBuilder& PipelineBuilder::set_pnext(void* pnext) {
    this->pnext = pnext;
    return *this;
}
