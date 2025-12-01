#ifndef EFFECT_VULKAN_COMMON_H
#define EFFECT_VULKAN_COMMON_H

#include <cstdint>
namespace effect::api::vulkan {

enum class BufferType {
    eVertex,
    eVertexDirect,
    eIndex,
    eIndexDirect,
    eStaging,
    eGeneral,
    eUniform,
};

using TextureID = uint32_t;
using MaterialID = uint32_t;
using PipelineID = uint32_t;
using TransformID = uint32_t;
using RenderObjectID = uint32_t;
using SamplerID = uint32_t;
using MeshID = uint32_t;
using NodeID = uint32_t;

enum class MaterialType : uint8_t {
    eOpaque,
    eTransparent,
    eColour,
};

} // namespace effect::api::vulkan

#endif
