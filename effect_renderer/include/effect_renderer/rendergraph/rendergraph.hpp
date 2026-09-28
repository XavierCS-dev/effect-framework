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
#include <functional>
#include <memory>
#include <string_view>
#include <unordered_map>
#include <vector>
#include <vulkan/vulkan.hpp>

namespace effect::renderer {

class RenderGraph {
  public:
    ImageUsage latest_swapchain_usage() { return m_swapchain_image.usage; };

    explicit RenderGraph(const vulkan::Device& device,
                         vulkan::GPUResources& resources);

    static std::unique_ptr<RenderGraph> build(const vulkan::Device& device,
                                              vulkan::GPUResources& resources);

    RenderGraph& operator=(const RenderGraph&) = delete;
    RenderGraph(const RenderGraph&) = delete;
    RenderGraph& operator=(RenderGraph&&) = delete;
    RenderGraph(RenderGraph&&) = delete;

    void destroy();

    /// Execute deferred operations
    void begin_frame();

    /// Declare the use of a buffer in the graph. The ID points to the actual
    /// buffer handle, and the reference id serves as a reference to the
    /// resource within the graph. Returns success
    bool declare_buffer(BufferID id, uint32_t reference_id);
    /// Declare the use of an image in the graph. The ID points to
    /// the actual image handle, and the reference id serves as a
    /// reference to the resource within the graph. Return success
    // The scaling controls whether an image will be scaled in line with the
    // swapchain
    bool declare_image(ImageID id, uint32_t reference_id,
                       vulkan::ImageScaling scaling);
    /// Declare the use of a pipeline in the graph. The ID points to the
    /// actual pipeline handle, and the reference_id serves as a reference to
    /// the resource within the graph
    void declare_pipeline(PipelineID id, uint32_t reference_id);

    /// Add a graphics pass to the rendergraph
    void add_pass(GraphicsPass& pass);
    void add_pass(ComputePass& pass);

    void update_swapchain_scaled_images(uint32_t width, uint32_t height);

    /// Execute the rendergraph after compilation has been performed, the
    /// command buffer begin and end is expected to be managed by the renderer
    void execute(vk::CommandBuffer cmd, vk::Image swapchain_image,
                 vk::ImageView swapchain_image_view,
                 vk::Extent2D swapchain_extent);

    /// Reset the state of the graph without clearing memory allocations.
    void reset();

    /// Compile the rendergraph
    void compile();

  private:
    void reset_swapchain_usage();

    struct PassState {
        std::vector<BufferBarrier> buffer_barriers{};
        std::vector<ImageBarrier> image_barriers{};
        std::optional<SwapchainImageBarrier> swapchain_image_barrier{};
        PipelineID pipeline{};
        std::function<void(RenderContext&)> m_callback{};
    };
    PassState build_pass_state(const RenderPass& pass);

    const vulkan::Device& m_device;
    vulkan::GPUResources& m_resources;
    // This may need to become an std variant of the different pass types
    std::vector<RenderPass> m_passes{};
    std::vector<PassState> m_pass_states{};
    std::unordered_map<uint32_t, BufferResource> m_buffers{};
    std::unordered_map<uint32_t, ImageResource> m_images{};
    std::unordered_map<uint32_t, PipelineID> m_pipelines{};
    std::vector<vulkan::ScaledImage> m_swapchain_scaled_images{};
    SwapchainImageResource m_swapchain_image{};
    std::deque<std::function<void()>> m_deffered_ops{};
};

} // namespace effect::renderer

#endif
