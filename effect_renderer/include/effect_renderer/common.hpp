#ifndef EFFECT_RENDERER_COMMON_HPP
#define EFFECT_RENDERER_COMMON_HPP

#include <effect_renderer/gen_vec/gen_vec.hpp>

namespace effect::renderer {

using TextureID = GenIndex;
using MaterialID = GenIndex;
using PipelineID = GenIndex;
using TransformID = GenIndex;
using RenderObjectID = GenIndex;
using SamplerID = GenIndex;
using MeshID = GenIndex;
using NodeID = GenIndex;
using RenderInstanceBlockID = GenIndex;

enum class PresentMode {
    eVsync,
    eUnlocked,
};

} // namespace effect::renderer

#endif
