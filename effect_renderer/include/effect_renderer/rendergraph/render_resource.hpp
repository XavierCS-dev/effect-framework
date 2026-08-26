#ifndef EFFECT_RENDERER_RENDER_RESOURCE_HPP
#define EFFECT_RENDERER_RENDER_RESOURCE_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_renderer/common.hpp"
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

enum class ResourceLifetime {
    eTransient,
    ePersistant,
};

struct ResourceUsage {
    ShaderUsage usage{};
    ShaderStage stage{};
    ShaderAccess access{};
};

struct BufferResource {
    BufferID buffer{};
    ResourceUsage usage{};
};

struct ColourAttachmentResource {
    ColourAttachmentID buffer{};
    ResourceUsage usage{};
};

struct DepthAttachmentResource {
    DepthAttachmentID buffer{};
    ResourceUsage usage{};
};

struct SwapchainImageResource {
    ResourceUsage usage{};
};

} // namespace effect::renderer

#endif
