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
#include <vector>

namespace effect::renderer {

class RenderGraph;

struct RenderJob {
    RenderContext context;
    std::function<void(RenderContext&)> func{};
    vulkan::Pipeline& pipeline;
};

struct RenderPass {
    std::string name{};
    std::unordered_map<uint32_t, BufferUsage> buffers{};
    std::unordered_map<uint32_t, ImageUsage> images{};
    std::optional<ImageUsage> swapchain_image{};
    std::optional<uint32_t> pipeline{};
    std::function<void(RenderContext&)> callback{};
};

class ComputePass {
  public:
    std::string_view name() const { return m_pass.name; }

    ComputePass(std::string_view name) : m_pass{{std::string(name)}} {}

    void add_storage_buffer(uint32_t buffer, ShaderAccess access);
    void add_storage_image(uint32_t image, ShaderAccess access);
    void set_callback(std::function<void(RenderContext&)> callback);
    void set_pipeline(uint32_t pipeline);

  private:
    RenderPass&& consume();

    RenderPass m_pass{};

    friend RenderGraph;
};

class GraphicsPass {
  public:
    std::string_view name() const { return m_pass.name; }

    GraphicsPass(std::string_view name) : m_pass{{std::string(name)}} {}

    void add_storage_buffer(uint32_t buffer, vk::PipelineStageFlags2 stages,
                            ShaderAccess access);
    void add_vertex_buffer(uint32_t buffer);
    void add_index_buffer(uint32_t buffer);
    void add_colour_attachment(uint32_t image, RenderAttachmentUsage usage);
    void add_depth_attachment(uint32_t image, RenderAttachmentUsage usage);
    void add_swapchain_image();

    void set_callback(std::function<void(RenderContext&)> callback);

    void set_pipeline(uint32_t pipeline);

  private:
    RenderPass&& consume();

    RenderPass m_pass{};

    friend RenderGraph;
};

} // namespace effect::renderer

#endif
