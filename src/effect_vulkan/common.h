#ifndef EFFECT_VULKAN_COMMON_H
#define EFFECT_VULKAN_COMMON_H

#include "effect/gen_vec/gen_vec.h"
#include <cstdint>
#include <vulkan/vulkan_core.h>
namespace effect::api::vulkan {

enum class BufferType {
    eVertex,
    eIndex,
    eStaging,
    eGeneral,
    eUniform,
};

using TextureID = GenIndex;
using MaterialID = GenIndex;
using PipelineID = GenIndex;
using TransformID = GenIndex;
using RenderObjectID = GenIndex;
using SamplerID = GenIndex;
using MeshID = GenIndex;
using NodeID = GenIndex;

enum class MaterialType : uint8_t {
    eOpaque,
    eTransparent,
    eColour,
};

} // namespace effect::api::vulkan

#endif
