#ifndef EFFECT_RENDERER_RENDERPASS_HPP
#define EFFECT_RENDERER_RENDERPASS_HPP

#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include <cstdint>
#include <functional>
#include <string_view>
#include <unordered_map>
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
    eCompute = 1 << 2,
};

enum class RenderPassType {
    eGraphics,
    eCompute,
    eTransfer,
};

// TODO: Consider the fact that handles may go stale..eg reallocation!
// also don't store barriers in handles, store elsewhere
struct RenderImageHandle {
    vulkan::Image& image;
};

struct RenderBufferHandle {
    vulkan::UnmanagedBuffer& buffer;
};

// Each time a render pass is added, and it happens to write to this resource,
// that is considered a new version. So render pass order matters
struct RenderResource {
    std::string id{};
    uint32_t version{};
};

struct ResourceUsage {
    ShaderUsage usage{};
    ShaderStage stage{};
    ShaderAccess access{};
};

struct RenderContext {
    vk::CommandBuffer cmd{};
    std::vector<RenderImageHandle> images{};
    std::vector<RenderBufferHandle> buffers{};
};

struct RenderJob {
    RenderContext context;
    std::function<void(RenderContext&)> func{};
    vulkan::Pipeline& pipeline;
};

class RenderPass {
  public:
    RenderPass(std::string_view name, RenderPassType pass_type)
        : m_name{std::string(name)}, m_pass_type{pass_type} {}

    // TODO: Customise parameters as makes sense for each resource, think in
    // terms of what I will do with the resources, not all the possible random
    // combinations a user should / shouldn't be able to do. Make bad state
    // impossible to represent
    RenderPass& add_storage_buffer(std::string_view resource, ShaderStage stage,
                                   ShaderAccess access);
    RenderPass& add_vertex_buffer(std::string_view resource);
    RenderPass& add_index_buffer(std::string_view resource);

    // Access doesn't really make sense for colour and depth attachment, maybe
    // attachment usage should be created?
    RenderPass& add_colour_attachment(std::string_view resource,
                                      RenderAttachmentUsage usage);
    RenderPass& add_depth_attachment(std::string_view resource,
                                     RenderAttachmentUsage usage);

    RenderPass& set_callback(std::function<void(RenderContext&)> callback);

  private:
    std::string m_name{};
    RenderPassType m_pass_type{};
    std::unordered_map<std::string, ResourceUsage> m_usages{};
    std::function<void(RenderContext&)> m_callback{};
};

} // namespace effect::renderer

#endif
