#ifndef EFFECT_RENDERER_RENDER_RESOURCE_HPP
#define EFFECT_RENDERER_RENDER_RESOURCE_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include <cstdint>
#include <string>
namespace effect::renderer {
enum class ShaderAccess {
    eRead,
    eWrite,
    eReadWrite,
};

enum class ShaderUsage {
    eVertexBuffer,
    eIndexBuffer,
    eStorageBuffer,
    eColourAttachment,
    eDepthAttachment,
    eSampledImage,
};

enum class RenderAttachmentUsage { eLocalRead, eRenderTarget };

enum class ShaderStage : uint32_t {
    eVertex = 1,
    eFragment = 1 << 1,
};

enum class RenderPassType {
    eGraphics,
    eCompute,
    eTransfer,
};

enum class ResourceLifetime {
    eTransient,
    ePersistant,
};

struct ImageResourceHandle {
    common::GenIndex idx{};
};

struct BufferResourceHandle {
    common::GenIndex idx{};
};

struct ResourceUsage {
    ShaderUsage usage{};
    ShaderStage stage{};
    ShaderAccess access{};
};

} // namespace effect::renderer

#endif
