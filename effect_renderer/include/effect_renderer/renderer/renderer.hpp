#ifndef EFFECT_RENDERER_RENDERER_HPP
#define EFFECT_RENDERER_RENDERER_HPP

#include "effect_renderer/common.hpp"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/rendergraph/rendergraph.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/image/colour_attachment.hpp"
#include "effect_vulkan/image/depth_attachment.hpp"
#include "effect_vulkan/pipeline/graphics_pipeline.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "effect_vulkan/queue/queue.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "vulkan/vulkan.hpp"
#include <memory>
#include <vector>

namespace effect::renderer::vulkan {

struct RendererDesc {
    std::string_view app_name;
    bool debug;
    uint32_t window_width;
    uint32_t window_height;
    vk::SurfaceKHR surface;
    PresentMode present_mode;
};

class Renderer {
  public:
    Instance& instance() { return m_instance; };
    vk::SurfaceKHR surface() { return m_swapchain.surface(); };

    Renderer(Instance instance, std::unique_ptr<Device> device, Queue queue,
             Swapchain swapchain, std::unique_ptr<TransferQueue> transfer_queue,
             std::unique_ptr<GPUResources> gpu_resources,
             std::vector<Frame> frames)
        : m_instance{std::move(instance)}, m_device{std::move(device)},
          m_queue{std::move(queue)}, m_swapchain{std::move(swapchain)},
          m_transfer_queue{std::move(transfer_queue)},
          m_gpu_resources{std::move(gpu_resources)},
          m_frames{std::move(frames)} {}

    static std::unique_ptr<Renderer> build(const RendererDesc& desc,
                                           Instance instance);

    void wait_idle();
    void resize(uint32_t width, uint32_t height);

    void begin_frame();
    void end_frame();

    GraphicsPipelineID
    create_graphics_pipeline(const GraphicsPipelineDesc& desc) {
        return m_gpu_resources->create_graphics_pipeline(desc);
    }
    ColourAttachmentID
    create_colour_attachment(const ColourAttachmentDesc& desc) {
        return m_gpu_resources->create_colour_attachment(desc);
    }
    DepthAttachmentID create_depth_attachment(const DepthAttachmentDesc& desc) {
        return m_gpu_resources->create_depth_attachment(desc);
    }

    std::unique_ptr<RenderGraph> create_render_graph() {
        return RenderGraph::build(*m_device);
    }

    void execute_render_graph(RenderGraph& graph) {
        auto& current_frame = m_frames[m_frame_indices.frame_in_flight];
        graph.execute(current_frame.command_buffer(), *m_gpu_resources,
                      current_frame.swapchain_image,
                      current_frame.swapchain_image_view);
    }

    Renderer& operator=(const Renderer) = delete;
    Renderer(const Renderer&) = delete;
    Renderer& operator=(Renderer&&) = delete;
    Renderer(Renderer&& other) = delete;
    ~Renderer();

  private:
    void m_resize();

    Instance m_instance;
    std::unique_ptr<Device> m_device;
    Queue m_queue;
    Swapchain m_swapchain;
    std::unique_ptr<TransferQueue> m_transfer_queue;
    std::unique_ptr<GPUResources> m_gpu_resources;
    std::vector<Frame> m_frames{};
    FrameIndices m_frame_indices{0, 0};
    bool m_resize_needed{false};
    vk::Extent2D m_new_size{};
};

} // namespace effect::renderer::vulkan

#endif
