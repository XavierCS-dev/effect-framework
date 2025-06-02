#ifndef EFFECT_EFFECT_PIPELINE_DESCRIPTOR_H
#define EFFECT_EFFECT_PIPELINE_DESCRIPTOR_H

#include "effect/util/util_macros.h"
namespace effect {

struct PipelineLayoutDesc {};

struct PipelineDesc {
    SETTER(PipelineLayoutDesc, layout, layout)
    PipelineLayoutDesc layout;
};

struct PushConstantsDesc {};

} // namespace effect

#endif
