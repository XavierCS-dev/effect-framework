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

struct ImageGraphState {
    vk::ImageLayout layout{};
    vk::AccessFlags2 access_mask{};
    vk::PipelineStageFlags2 stage_mask{};
};

struct BufferGraphState {
    vk::AccessFlags2 access_mask{};
    vk::PipelineStageFlags2 stage_mask{};
};

struct BufferResource {
    BufferID buffer{};
    BufferGraphState state{};
};

struct ColourAttachmentResource {
    ColourAttachmentID attachment{};
    ImageGraphState state{};
};

struct DepthAttachmentResource {
    DepthAttachmentID attachment{};
    ImageGraphState state{};
};

struct SwapchainImageResource {
    ImageGraphState state{};
};

} // namespace effect::renderer

#endif
