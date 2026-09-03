#ifndef EFFECT_RENDERER_RENDERGRAPH_HPP
#define EFFECT_RENDERER_RENDERGRAPH_HPP

#include "effect_renderer/common.hpp"
#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_renderer/rendergraph/renderpass.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "vulkan/vulkan.hpp"
#include <memory>
#include <string_view>
#include <unordered_map>
#include <vector>
#include <vulkan/vulkan.hpp>

namespace effect::renderer {

class RenderGraph {
  public:
    bool writes_swapchain() { return m_swapchain_image.has_value(); }

    explicit RenderGraph(const vulkan::Device& device) : m_device{device} {}

    static std::unique_ptr<RenderGraph> build(const vulkan::Device& device);

    RenderGraph& operator=(const RenderGraph&) = delete;
    RenderGraph(const RenderGraph&) = delete;
    RenderGraph& operator=(RenderGraph&&) = delete;
    RenderGraph(RenderGraph&&) = delete;

    void destroy();

    /// Declare the use of a buffer in the graph. The ID points to the actual
    /// buffer handle, and the name serves as a reference to the resource within
    /// the graph
    void declare_buffer(BufferID id, std::string_view name);
    /// Declare the use of a colour attachment in the graph. The ID points to
    /// the actual colour attachment handle, and the name serves as a reference
    /// to the resource within the graph
    void declare_colour_attachment(ColourAttachmentID id,
                                   std::string_view name);
    /// Declare the use of a depth attachment in the graph. The ID points to the
    /// actual depth attachment handle, and the name serves as a reference to
    /// the resource within the graph
    void declare_depth_attachment(DepthAttachmentID id, std::string_view name);
    /// Declare the use of a swapchain image in the graph. The name serves as a
    /// reference to the resource within the graph
    void declare_swapchain_image();

    /// Declare the use of a pipeline in the graph. The ID points to the
    /// actual pipeline handle, and the name serves as a reference to
    /// the resource within the graph
    void declare_graphics_pipeline(GraphicsPipelineID id,
                                   std::string_view name);

    /// Add a graphics pass to the rendergraph
    void add_pass(const GraphicsPass& pass);

    /// Execute the rendergraph after compilation has been performed, the
    /// command buffer begin and end is expected to be managed by the renderer
    void execute(vk::CommandBuffer cmd, vulkan::GPUResources& gpu_resources,
                 vk::Image swapchain_image, vk::ImageView swapchain_image_view,
                 vk::Extent2D swapchain_extent);

    /// Compile the rendergraph
    void compile();

  private:
    struct GraphicsPassState {
        std::vector<BufferBarrier> buffer_barriers{};
        std::vector<ColourAttachmentBarrier> colour_attachment_barriers{};
        std::vector<DepthAttachmentBarrier> depth_attachment_barriers{};
        std::optional<SwapchainImageBarrier> swapchain_image_barrier{};
        GraphicsPipelineID pipeline{};
        std::function<void(RenderContext&)> m_callback{};
    };
    GraphicsPassState build_graphics_pass_state(const GraphicsPass& pass);

    const vulkan::Device& m_device;
    vk::CommandPool m_command_pool;
    vk::CommandBuffer m_command_buffer;
    // This may need to become an std variant of the different pass types
    std::vector<GraphicsPass> m_graphics_passes{};
    std::vector<GraphicsPassState> m_graphics_pass_states{};
    std::unordered_map<std::string_view, BufferResource> m_buffers{};
    std::unordered_map<std::string_view, ColourAttachmentResource>
        m_colour_attachments{};
    std::unordered_map<std::string_view, DepthAttachmentResource>
        m_depth_attachments{};
    std::unordered_map<std::string_view, GraphicsPipelineID>
        m_graphics_pipelines{};
    std::optional<SwapchainImageResource> m_swapchain_image{};
};

} // namespace effect::renderer

#endif
