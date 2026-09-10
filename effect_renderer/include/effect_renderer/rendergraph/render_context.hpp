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

    vk::RenderingAttachmentInfo
    colour_rendering_attachment_info(ColourAttachmentID attachment,
                                     vk::AttachmentLoadOp load_op,
                                     vk::ClearColorValue clear_colour = {});

    vk::RenderingAttachmentInfo
    depth_rendering_attachment_info(DepthAttachmentID attachment,
                                    vk::AttachmentLoadOp load_op);

    void bind_global_descriptors();

    void bind_pipeline();

    vk::CommandBuffer command_buffer;
    vk::ImageView swapchain_image;
    vulkan::Pipeline pipeline;
    vk::Extent2D swapchain_extent{};
    vk::Viewport viewport{};

  private:
    vulkan::GPUResources& m_gpu_resources;
    GlobalGraphicsDescriptors m_graphics_descriptors{};
};

} // namespace effect::renderer

#endif
