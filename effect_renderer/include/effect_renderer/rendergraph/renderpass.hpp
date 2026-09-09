#ifndef EFFECT_RENDERER_RENDERPASS_HPP
#define EFFECT_RENDERER_RENDERPASS_HPP

#include "effect_renderer/rendergraph/render_context.hpp"
#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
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

    void add_buffer_upload(std::string_view buffer, std::span<std::byte> data,
                           size_t offset);

    void add_buffer_transfer(std::string_view src, std::string_view dst,
                             size_t offset, size_t size);

  private:
    std::string_view m_name{};
};

class GraphicsPass {
  public:
    std::string_view name() const { return m_name; }

    GraphicsPass(std::string_view name) : m_name{std::string(name)} {}

    void add_storage_buffer(std::string_view buffer, ShaderStage stage,
                            ShaderAccess access);
    void add_vertex_buffer(std::string_view buffer);
    void add_index_buffer(std::string_view buffer);
    void add_colour_attachment(std::string_view attachment,
                               RenderAttachmentUsage usage);
    void add_depth_attachment(std::string_view attachment,
                              RenderAttachmentUsage usage);
    void add_swapchain_image();

    void set_callback(std::function<void(GraphicsContext&)> callback);

    void set_pipeline(std::string_view pipeline);

  private:
    std::string m_name{};
    std::unordered_map<std::string_view, BufferUsage> m_buffers{};
    std::unordered_map<std::string_view, ImageUsage> m_colour_attachments{};
    std::unordered_map<std::string_view, ImageUsage> m_depth_attachments{};
    std::optional<ImageUsage> m_swapchain_image{};
    std::string_view m_pipeline{};
    std::function<void(GraphicsContext&)> m_callback{};

    friend RenderGraph;
};

} // namespace effect::renderer

#endif
