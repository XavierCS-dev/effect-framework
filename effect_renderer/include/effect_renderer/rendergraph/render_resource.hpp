#ifndef EFFECT_RENDERER_RENDER_RESOURCE_HPP
#define EFFECT_RENDERER_RENDER_RESOURCE_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_renderer/common.hpp"
#include "vulkan/vulkan.hpp"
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
    eFragment = 2,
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

struct ImageUsage {
    vk::ImageLayout layout{};
    vk::PipelineStageFlags2 stages{};
    vk::AccessFlags2 access{};
};

struct BufferUsage {
    vk::PipelineStageFlags2 stages{};
    vk::AccessFlags2 access{};
};

struct BufferResource {
    BufferID buffer{};
    BufferUsage usage{};
};

struct ColourAttachmentResource {
    ColourAttachmentID attachment{};
    ImageUsage usage{};
};

struct DepthAttachmentResource {
    DepthAttachmentID attachment{};
    ImageUsage usage{};
};

struct SwapchainImageResource {
    ImageUsage usage{};
};

struct BufferBarrier {
    BufferID buffer{};
    BufferUsage src{};
    BufferUsage dst{};
};

struct ColourAttachmentBarrier {
    ColourAttachmentID attachment{};
    ImageUsage src{};
    ImageUsage dst{};
};

struct DepthAttachmentBarrier {
    DepthAttachmentID attachment{};
    ImageUsage src{};
    ImageUsage dst{};
};

struct SwapchainImageBarrier {
    ImageUsage src{};
    ImageUsage dst{};
};

} // namespace effect::renderer

#endif
