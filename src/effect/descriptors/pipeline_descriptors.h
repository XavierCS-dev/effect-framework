#ifndef EFFECT_EFFECT_PIPELINE_DESCRIPTORS_H
#define EFFECT_EFFECT_PIPELINE_DESCRIPTORS_H

#include "effect/descriptors/descriptors.h"
#include "effect/util/util_macros.h"
#include <vector>
namespace effect {

enum class PipelineBindPoint {
    Compute,
    Graphics,
};

struct PipelineLayoutDesc {};

struct GraphicsPipelineDesc {

    SETTER(PipelineLayoutDesc, layout, layout)
    SETTER_EMPLACE(ShaderDesc, shaders, shader)
    SETTER(PrimitiveTopology, primitive_topology, topology)
    SETTER(FrontFace, front_face, face)
    SETTER(PolygonMode, polygon_mode, mode)
    SETTER(bool, depth_test_enable, enable)
    SETTER(PipelineType, pipeline_type, type)

    PipelineLayoutDesc layout{};
    std::vector<ShaderDesc> shaders{};
    PrimitiveTopology primitive_topology;
    FrontFace front_face{};
    PolygonMode polygon_mode{};
    bool depth_test_enable{};
    PipelineType pipeline_type{};
};

} // namespace effect

#endif
