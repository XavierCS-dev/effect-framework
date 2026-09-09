#ifndef EFFECT_RENDERER_RENDER_CONTEXT_HPP
#define EFFECT_RENDERER_RENDER_CONTEXT_HPP

#include "effect_renderer/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "vulkan/vulkan.hpp"
#include <optional>
#include <span>
#include <vector>

namespace effect::renderer {

struct ColourAttachmentInfo {
    ColourAttachmentID attachment;
    vk::AttachmentLoadOp load_op{};
    vk::ClearColorValue clear_value{};
};

struct DepthAttachmentInfo {
    DepthAttachmentID attachment;
    vk::AttachmentLoadOp load_op{};
};

class GraphicsContext {
  public:
    GraphicsContext(vulkan::GPUResources& gpu_resources, vk::CommandBuffer cmd,
                    vk::ImageView swapchain_image, vulkan::Pipeline pipeline,
                    GlobalGraphicsDescriptors descriptors,
                    vk::Extent2D swapchain_exent, vk::Viewport viewport)
        : command_buffer{cmd}, swapchain_image{swapchain_image},
          pipeline{pipeline}, swapchain_extent{swapchain_exent},
          viewport{viewport}, m_gpu_resources{gpu_resources},
          m_graphics_descriptors(descriptors) {}

    const vulkan::UnmanagedBuffer& get(BufferID buffer);
    const vulkan::ColourAttachment& get(ColourAttachmentID colour_attachment);
    const vulkan::DepthAttachment& get(DepthAttachmentID depth_attachment);

    vk::DeviceAddress get_buffer_address(BufferID buffer);

    void bind_global_descriptors();

    void bind_pipeline();

    template <typename T>
    void push_constants(vk::ShaderStageFlags shader_stage, size_t offset,
                        T data);

    void begin_rendering();

    void end_rendering();

    /// Set the viewport based on the renderer viewport
    void set_viewport();
    /// Set the scissor based on user selection
    void set_scissor(vk::Offset2D offset, vk::Extent2D size);
    void set_colour_attachments(std::span<ColourAttachmentInfo> attachments);
    void set_depth_attachments(std::span<DepthAttachmentInfo> attachments);
    void set_colour_attachments(std::vector<ColourAttachmentInfo> attachments);
    void set_depth_attachments(std::vector<DepthAttachmentInfo> attachments);

    vk::CommandBuffer command_buffer;
    vk::ImageView swapchain_image;
    vulkan::Pipeline pipeline;
    vk::Extent2D swapchain_extent{};
    vk::Viewport viewport{};

  private:
    vulkan::GPUResources& m_gpu_resources;
    GlobalGraphicsDescriptors m_graphics_descriptors{};
    std::vector<ColourAttachmentInfo> m_colour_attachments{};
    std::vector<DepthAttachmentInfo> m_depth_attachments{};
};

template <typename T>
void GraphicsContext::push_constants(vk::ShaderStageFlags shader_stage,
                                     size_t offset, T data) {
    command_buffer.pushConstants(pipeline.layout, shader_stage, offset,
                                 sizeof(T), &data);
}

} // namespace effect::renderer

#endif
