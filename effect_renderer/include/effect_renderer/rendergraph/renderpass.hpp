#ifndef EFFECT_RENDERER_RENDERPASS_HPP
#define EFFECT_RENDERER_RENDERPASS_HPP

#include "effect_renderer/rendergraph/render_context.hpp"
#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "vulkan/vulkan.hpp"
#include <cstddef>
#include <functional>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>

namespace effect::renderer {

class RenderGraph;

struct RenderJob {
    GraphicsContext context;
    std::function<void(GraphicsContext&)> func{};
    vulkan::Pipeline& pipeline;
};

class TransferPass {
  public:
    std::string_view name() const { return m_name; }

    TransferPass(std::string_view name) : m_name{std::string(name)} {}

    void add_buffer_upload(uint32_t buffer, std::span<std::byte> data,
                           size_t offset);

    void add_buffer_transfer(uint32_t src, uint32_t dst, size_t offset,
                             size_t size);

  private:
    std::string_view m_name{};
};

class GraphicsPass {
  public:
    std::string_view name() const { return m_name; }

    GraphicsPass(std::string_view name) : m_name{std::string(name)} {}

    void add_storage_buffer(uint32_t buffer, GraphicsShaderStage stages,
                            ShaderAccess access);
    void add_vertex_buffer(uint32_t buffer);
    void add_index_buffer(uint32_t buffer);
    void add_colour_attachment(uint32_t attachment,
                               RenderAttachmentUsage usage);
    void add_depth_attachment(uint32_t attachment, RenderAttachmentUsage usage);
    void add_swapchain_image();

    void set_callback(std::function<void(GraphicsContext&)> callback);

    void set_pipeline(uint32_t pipeline);

  private:
    std::string m_name{};
    std::unordered_map<uint32_t, BufferUsage> m_buffers{};
    std::unordered_map<uint32_t, ImageUsage> m_colour_attachments{};
    std::unordered_map<uint32_t, ImageUsage> m_depth_attachments{};
    std::optional<ImageUsage> m_swapchain_image{};
    std::optional<uint32_t> m_pipeline{};
    std::function<void(GraphicsContext&)> m_callback{};

    friend RenderGraph;
};

} // namespace effect::renderer

#endif
