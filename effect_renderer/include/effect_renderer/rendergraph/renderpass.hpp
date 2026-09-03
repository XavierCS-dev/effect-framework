#ifndef EFFECT_RENDERER_RENDERPASS_HPP
#define EFFECT_RENDERER_RENDERPASS_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/image/colour_attachment.hpp"
#include "effect_vulkan/image/depth_attachment.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "vulkan/vulkan.hpp"
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace effect::renderer {

class RenderGraph;

class RenderContext {
  public:
    RenderContext(vulkan::GPUResources& gpu_resources, vk::CommandBuffer cmd,
                  vk::ImageView swapchain_image, vulkan::Pipeline pipeline,
                  GlobalGraphicsDescriptors descriptors,
                  vk::Extent2D swapchain_exent)
        : command_buffer{cmd}, swapchain_image{swapchain_image},
          pipeline{pipeline}, swapchain_extent{swapchain_exent},
          m_gpu_resurces{gpu_resources}, m_graphics_descriptors(descriptors) {}

    const vulkan::UnmanagedBuffer& get(BufferID buffer) {
        return m_gpu_resurces.get(buffer).value();
    }
    const vulkan::ColourAttachment& get(ColourAttachmentID colour_attachment) {
        return m_gpu_resurces.get(colour_attachment).value();
    }
    const vulkan::DepthAttachment& get(DepthAttachmentID depth_attachment) {
        return m_gpu_resurces.get(depth_attachment).value();
    }

    void bind_global_descriptors() {
        command_buffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                                          pipeline.layout, 0,
                                          m_graphics_descriptors, {});
    }

    void bind_pipeline() {
        command_buffer.bindPipeline(vk::PipelineBindPoint::eGraphics,
                                    pipeline.pipeline);
    }

    vk::CommandBuffer command_buffer;
    vk::ImageView swapchain_image;
    vulkan::Pipeline pipeline;
    vk::Extent2D swapchain_extent{};

  private:
    vulkan::GPUResources& m_gpu_resurces;
    GlobalGraphicsDescriptors m_graphics_descriptors{};
};

struct RenderJob {
    RenderContext context;
    std::function<void(RenderContext&)> func{};
    vulkan::Pipeline& pipeline;
};

// TODO: Split into Graphics and compute pass instead of using pass type, as
// some options don't make sense for a compute pass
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

    void set_callback(std::function<void(RenderContext&)> callback);

    void set_pipeline(std::string_view pipeline);

  private:
    std::string m_name{};
    std::unordered_map<std::string_view, BufferUsage> m_buffers{};
    std::unordered_map<std::string_view, ImageUsage> m_colour_attachments{};
    std::unordered_map<std::string_view, ImageUsage> m_depth_attachments{};
    std::optional<ImageUsage> m_swapchain_image{};
    std::string_view m_pipeline{};
    std::function<void(RenderContext&)> m_callback{};

    friend RenderGraph;
};

} // namespace effect::renderer

#endif
